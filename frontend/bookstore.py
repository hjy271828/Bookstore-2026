"""Translate form fields into single Bookstore commands and read framed replies."""

import re
import subprocess


class Rejected(Exception):
    """An operation the user can correct and retry."""


ERRORS = {
    "su": "登录失败。请检查账号和密码，免密登录仅适用于更低权限的账号。",
    "register": "注册失败，请检查输入或换一个账号。",
    "useradd": "请检查账号是否已存在，以及所选身份是否低于当前身份。",
    "delete": "账号不存在或仍在登录中，请先退出该账号。",
    "passwd": "请检查账号和原密码。",
    "show": "请检查查询内容，按关键词精确查询时只能填写一个关键词。",
    "buy": "购买失败，请检查库存和购买数量。",
    "select": "无法选书，请检查 ISBN。",
    "modify": "保存失败，请检查 ISBN 是否重复、文字格式和关键词。",
    "import": "请先选书，并填写正整数数量和大于零的进货总额。",
    "finance": "请输入有效的交易笔数，不能超过已有交易笔数。",
}

# An optional argument is marked with '?'. Never accept a raw command line.
COMMANDS = {
    "su": "su user password?",
    "logout": "logout",
    "register": "register user password username",
    "passwd": "passwd user old? password",
    "useradd": "useradd user password role username",
    "delete": "delete user",
    "buy": "buy ISBN quantity",
    "select": "select ISBN",
    "import": "import quantity cost",
    "finance": "show finance count?",
    "transactions": "report finance",
    "employees": "report employee",
    "log": "log",
}
BOOK_FIELDS = ("ISBN", "name", "author", "keyword", "price")


def command(action, fields):
    if not isinstance(fields, dict) or any(
        not isinstance(value, str) or re.search(r'[\s\x00-\x1f\x7f]', value)
        for value in fields.values()
    ):
        raise Rejected("输入中不能含有空格、换行或控制字符。")
    if action in ("show", "modify"):
        args = []
        for key in BOOK_FIELDS:
            if key not in fields:
                continue
            value = fields[key]
            if not value:
                raise Rejected("已填写的图书字段不能清空。")
            if key in ("name", "author", "keyword"):
                value = f'"{value}"'
            args.append(f"-{key}={value}")
        if action == "show" and (len(args) > 1 or "price" in fields):
            raise Rejected(ERRORS[action])
        if action == "modify" and not args:
            raise Rejected("请至少修改一项信息。")
        return " ".join([action, *args])

    if action not in COMMANDS:
        raise Rejected("不支持的操作。")
    parts = []
    for token in COMMANDS[action].split():
        if not parts or token in ("finance", "employee"):
            parts.append(token)
        elif fields.get(token.rstrip("?")):
            parts.append(fields[token.rstrip("?")])
        elif not token.endswith("?"):
            raise Rejected("请填写所有必填项。")
    if action == "useradd" and fields["role"] not in ("1", "3"):
        raise Rejected("请选择顾客或员工。")
    return " ".join(parts)


def parse_report(action, lines):
    """Decode the existing printable reports, including details and transactions."""
    rows = []
    if action == "transactions":
        for line in lines:
            cols = line.split()
            if len(cols) == 7 and cols[0].isdigit():
                rows.append(cols)
        return rows
    if action == "employees":
        summary = []
        employee = None
        for line in lines:
            if line.startswith("  Employee: "):
                employee = line.split()[-1]
            elif employee is None:
                cols = line.split()
                if len(cols) == 7 and cols[1].isdigit():
                    summary.append(cols)
            else:
                match = re.match(r"^\s*(\d+)\s+(\w+(?: (?:finance|employee))?)  +(\S*)  +(SUCCESS|FAILED)\s+(.*)$", line)
                if match:
                    number, name, target, status, args = match.groups()
                    rows.append([number, employee, name, target, status, args.strip()])
        return {"summary": summary[:-1], "rows": rows}  # Last line is TOTAL.
    for line in lines:
        match = re.match(r"^\s*\[(\d+)\]\s+(\w+)\s+\((\d)\)\s+(.+?)\s+(SUCCESS|FAILED)\s*$", line)
        if match:
            number, user, role, name, status = match.groups()
            rows.append(dict(number=number, user=user, role=role, name=name, status=status))
        elif rows and line.startswith("            "):
            key, _, value = line.strip().partition(" ")
            if key in ("Target", "Details", "Transaction", "Cumulative"):
                rows[-1][key] = value.strip()
    return rows


class Bookstore:
    def __init__(self, executable, directory):
        self.executable = executable
        self.directory = directory
        self.process = None
        self.stack = []
        self.start()

    def start(self):
        self.process = subprocess.Popen(
            [self.executable], cwd=self.directory, stdin=subprocess.PIPE,
            stdout=subprocess.PIPE, encoding="utf-8", start_new_session=True,
        )
        self.stack.clear()
        self.exchange("")  # Read the initial guest state without logging a command.

    def close(self, action="quit"):
        if self.process is None:
            return
        if self.process.poll() is None:
            self.process.stdin.write(action + "\n")
            self.process.stdin.flush()
        self.process.stdin.close()
        self.process.wait()
        self.process.stdout.close()
        self.process = None
        self.stack.clear()
        self.state = dict(role=0, user="", selected="", stack=self.stack)

    def exchange(self, line):
        self.process.stdin.write(line + "\n")
        self.process.stdin.flush()
        lines = []
        for result in self.process.stdout:
            if result.startswith("\x1e"):
                role, user, selected = result[1:-1].split("\t")
                self.state = dict(role=int(role), user=user, selected=selected,
                                  stack=self.stack)
                return lines
            lines.append(result.rstrip("\n"))
        raise BrokenPipeError("Bookstore stopped")

    def execute(self, action, fields):
        if action == "state":
            return
        if action in ("quit", "exit"):
            self.close(action)
            return
        if self.process is None:
            self.start()
        lines = self.exchange(command(action, fields))
        if "Invalid" in lines:
            raise Rejected(ERRORS.get(action, "操作失败，请检查当前权限或输入。"))
        if action == "su":
            self.stack.append(self.state["user"])
        elif action == "logout":
            self.stack.pop()
        elif action == "show":
            keys = (*BOOK_FIELDS, "stock")
            return [dict(zip(keys, line.split("\t"))) for line in lines if line]
        elif action == "buy":
            return lines[0]
        elif action == "finance":
            return lines[0].split()[1::2] if lines[0] else []
        elif action in ("transactions", "employees", "log"):
            return parse_report(action, lines)

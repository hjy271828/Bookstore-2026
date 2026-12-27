"""Exercise Web actions against the real C++ backend in disposable directories."""

import tempfile
import unittest

from bookstore import Bookstore, Rejected
from server import Workstation, build


class BookstoreTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.executable = build()

    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.store = Bookstore(self.executable, directory.name)
        self.addCleanup(self.store.close)

    def act(self, action, **fields):
        return self.store.execute(action, fields)

    def login(self):
        self.act("su", user="root", password="sjtu")

    def test_registration_password_and_permissions(self):
        self.assertRaises(Rejected, self.act, "show")
        self.act("register", user="reader", password="abc", username="A")
        self.act("su", user="reader", password="abc")
        self.assertRaises(Rejected, self.act, "select", ISBN="42")
        self.assertRaises(Rejected, self.act, "employees")
        self.assertRaises(Rejected, self.act, "passwd", user="reader", password="new")
        self.act("passwd", user="reader", old="abc", password="new")
        self.act("logout")
        self.act("su", user="reader", password="new")
        self.login()
        self.assertRaises(Rejected, self.act, "delete", user="reader")
        self.act("passwd", user="reader", password="reset")
        self.act("quit")
        self.assertEqual(self.store.state["role"], 0)
        self.act("su", user="reader", password="reset")
        self.act("logout")
        self.login()
        self.act("delete", user="reader")
        self.assertRaises(Rejected, self.act, "su", user="reader")

    def test_nested_selection_and_renamed_book(self):
        self.login()
        self.act("select", ISBN="first")
        self.login()
        self.assertEqual(self.store.state["selected"], "")
        self.act("select", ISBN="second")
        self.act("useradd", user="clerk", username="C", role="3", password="abc")
        self.act("su", user="clerk")
        self.act("select", ISBN="first")
        self.act("modify", ISBN="changed")
        self.act("logout")
        self.assertEqual(self.store.state["selected"], "second")
        self.act("logout")
        self.assertEqual(self.store.state["selected"], "changed")
        staff = self.act("employees")
        self.assertEqual(staff["summary"], [["clerk", "3", "3", "0", "0", "0", "1"]])
        self.assertEqual([row[2] for row in staff["rows"]], ["select", "modify", "logout"])

    def test_books_finance_and_persistence(self):
        self.login()
        self.assertEqual(self.act("show"), [])
        self.assertEqual(self.act("finance"), ["0.00", "0.00"])
        self.assertEqual(self.act("employees"), {"rows": [], "summary": []})
        self.act("select", ISBN='A"&<>')
        self.act("modify", name="远山", author="林木", keyword="自然|𰻝", price="12.35")
        self.act("import", quantity="10", cost="65.20")
        self.assertEqual(self.act("buy", ISBN='A"&<>', quantity="2"), "24.70")
        self.assertRaises(Rejected, self.act, "buy", ISBN='A"&<>', quantity="9")
        self.assertEqual(self.act("finance", count="0"), [])
        self.assertEqual(self.act("finance", count="1"), ["24.70", "0.00"])
        self.assertRaises(Rejected, self.act, "finance", count="3")
        self.act("exit")
        self.login()
        for key, value in dict(ISBN='A"&<>', name="远山", author="林木", keyword="𰻝").items():
            self.assertEqual(self.act("show", **{key: value})[0]["stock"], "8")
        self.assertEqual(self.act("finance"), ["24.70", "65.20"])
        self.assertEqual([r[2] for r in self.act("transactions")], ["IMPORT", "BUY"])
        events = self.act("log")
        self.assertEqual([r["Cumulative"] for r in events if "Transaction" in r][-1],
                         "+ 24.70 - 65.20")
        self.assertTrue(any(r["status"] == "FAILED" for r in events))

    def test_isolation_and_single_line_protocol(self):
        app = Workstation(self.store, False)
        guest, _ = app.request(None, dict(action="state"))
        session, cookie = app.request(None, dict(action="su", version=guest["version"],
                                                 fields=dict(user="root", password="sjtu")))
        self.assertRaises(Rejected, app.request, None, dict(action="state"))
        self.assertRaises(Rejected, app.request, cookie,
                          dict(action="logout", version=guest["version"]))
        for isbn in ("A\nlogout", "A\rquit", "A\tB", "A B", "A\0B"):
            self.assertRaises(Rejected, self.act, "select", ISBN=isbn)
        self.assertRaises(Rejected, self.act, "select", ISBN="图书")
        self.assertEqual(self.act("show"), [])
        self.assertEqual(self.act("log")[-2]["name"], "unknown")
        app.request(cookie, dict(action="quit", version=session["version"]))
        self.assertEqual(app.request(None, dict(action="state"))[0]["state"]["user"], "")


if __name__ == "__main__":
    unittest.main()

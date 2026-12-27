// Cloudflare serves static files. All business commands run in this tab.
import config from './config.js';

export const browserDemo = true;
const directory = '/data';
let runtime;
let failed = false;
const stack = [];

function command(action, fields) {
  for (const value of Object.values(fields)) {
    if (typeof value !== 'string' || /[\s\x00-\x1f\x7f]/u.test(value)) {
      throw new Error('输入中不能含有空格、换行或控制字符。');
    }
  }
  if (action === 'show' || action === 'modify') {
    const options = config.bookFields.filter(key => key in fields).map(key => {
      const value = fields[key];
      if (!value) throw new Error('已填写的图书字段不能清空。');
      const text = ['name', 'author', 'keyword'].includes(key);
      return '-' + key + '=' + (text ? '"' + value + '"' : value);
    });
    return [action, ...options].join(' ');
  }
  if (action === 'quit' || action === 'exit') return action;
  const tokens = config.commands[action].split(' ');
  return tokens.map((token, i) => {
    if (!i || token === 'finance' || token === 'employee') return token;
    const key = token.replace(/\?$/, '');
    if (fields[key]) return fields[key];
    if (!token.endsWith('?')) throw new Error('请填写所有必填项。');
    return '';
  }).filter(Boolean).join(' ');
}

// Decode the printable CLI tables into the same rows used by reports.js.
function decode(action, lines) {
  if (action === 'show') {
    const keys = [...config.bookFields, 'stock'];
    return lines.filter(Boolean).map(line => {
      const cols = line.split('\t');
      return Object.fromEntries(keys.map((key, i) => [key, cols[i]]));
    });
  }
  if (action === 'buy') return lines[0];
  if (action === 'finance') {
    if (!lines[0]) return [];
    const [, income, , expense] = lines[0].split(' ');
    return [income, expense];
  }
  if (action === 'transactions') {
    return lines.filter(s => /^\s*\d+\s+\w+\s+(BUY|IMPORT)\s/.test(s)).map(s => s.trim().split(/\s+/));
  }
  if (action === 'employees') {
    const summary = [], rows = [];
    let user;
    for (const line of lines) {
      if (line.startsWith('  Employee: ')) {
        user = line.trim().split(' ')[1];
      } else if (!user) {
        const cols = line.trim().split(/\s+/);
        if (cols.length === 7 && /^\d+$/.test(cols[1])) summary.push(cols);
      } else {
        const m = line.match(/^\s*(\d+)\s+(\w+(?: (?:finance|employee))?)  +(\S*)  +(SUCCESS|FAILED)\s+(.*)$/);
        if (m) rows.push([m[1], user, m[2], m[3], m[4], m[5].trim()]);
      }
    }
    summary.pop(); // TOTAL
    return { summary, rows };
  }
  if (action === 'log') {
    const rows = [];
    for (const line of lines) {
      const m = line.match(/^\s*\[(\d+)\]\s+(\w+)\s+\((\d)\)\s+(.+?)\s+(SUCCESS|FAILED)\s*$/);
      if (m) {
        const [, number, user, role, name, status] = m;
        rows.push({ number, user, role, name, status });
      } else {
        const detail = line.match(/^\s+(Target|Details|Transaction|Cumulative)\s+(.*)$/);
        if (detail && rows.length) rows.at(-1)[detail[1]] = detail[2].trim();
      }
    }
    return rows;
  }
}

// IDBFS keeps a memory copy. Two tabs must not overwrite each other's files.
function lockStore() {
  if (!navigator.locks) throw new Error('请通过 HTTPS 或本机地址使用支持 Web Locks 的浏览器。');
  return new Promise((resolve, reject) => {
    navigator.locks.request('folio-bookstore', { ifAvailable: true }, lock => {
      if (!lock) {
        reject(new Error('此浏览器已打开书店。请先关闭另一标签页，再重新连接。'));
        return;
      }
      return new Promise(release => {
        addEventListener('pagehide', () => release(), { once: true });
        addEventListener('pageshow', event => { if (event.persisted) location.reload(); });
        resolve(release);
      });
    }).catch(reject);
  });
}

function sync(fs, load) {
  return new Promise((resolve, reject) => {
    fs.syncfs(load, error => {
      if (!error) return resolve();
      failed = true;
      reject(new Error(load ? '无法读取书库，请允许浏览器使用网站存储。'
        : '本次操作未能保存。请检查浏览器存储空间，刷新后核对结果。'));
    });
  });
}

const dataFiles = fs => fs.readdir(directory).filter(name => name.endsWith('.dat'))
  .map(name => directory + '/' + name);

// IDBFS compares timestamps, not contents. Consecutive writes can share a
// clock tick, especially in browsers with reduced timer precision.
async function save(engine, started) {
  const { fs } = engine;
  const now = Date.now();
  engine.stamp = Math.max(engine.stamp, now) + 1;
  for (const path of dataFiles(fs)) {
    const time = fs.stat(path).mtime.getTime();
    if (time >= started && time <= now) fs.utime(path, engine.stamp, engine.stamp);
  }
  await sync(fs, false);
}

function execute(engine, line) {
  const [text, session] = engine.run(line).split('\x1e');
  const [role, user, selected] = session.split('\t');
  const lines = text.split('\n');
  lines.pop(); // The final newline is not part of the result.
  return { state: { role: Number(role), user, selected, stack }, lines };
}

function seed(engine) {
  for (const line of config.seed) {
    const { lines } = execute(engine, line);
    if (lines.includes('Invalid')) throw new Error('演示数据初始化失败。');
  }
}

async function openStore() {
  const release = await lockStore();
  try {
    const { default: createBookstore } = await import('./bookstore_wasm.js');
    const module = await createBookstore();
    const fs = module.FS;
    fs.mkdir(directory);
    fs.mount(module.IDBFS, {}, directory);
    await sync(fs, true);
    const files = dataFiles(fs);
    const stamp = Math.max(0, ...files.map(path => fs.stat(path).mtime.getTime()));
    const engine = { fs, run: module.cwrap('bookstore_command', 'string', ['string']), release, stamp };
    if (!files.length) {
      seed(engine);
      await save(engine, 0);
    }
    return engine;
  } catch (error) {
    release();
    console.error(error);
    throw new Error('无法打开演示书库。请检查网页资源是否完整，并允许此网站使用浏览器存储。');
  }
}

export async function request(action, fields) {
  if (failed) throw new Error('书库已暂停写入，请刷新页面后重试。');
  runtime ??= openStore();
  const engine = await runtime;
  const started = Date.now();
  let line = '';
  if (action === 'reset-demo') {
    if (stack.length) throw new Error('请先退出所有账号。');
    for (const path of dataFiles(engine.fs)) engine.fs.unlink(path);
    seed(engine);
  } else if (action !== 'state') {
    line = command(action, fields);
  }
  const { state, lines } = execute(engine, line);
  // Queries and rejected commands also write operation records.
  if (action !== 'state') await save(engine, started);
  if (lines.includes('Invalid')) throw new Error(config.errors[action] || '操作失败，请检查权限和输入。');
  if (action === 'su') stack.push(state.user);
  if (action === 'logout') stack.pop();
  if (action === 'quit' || action === 'exit') {
    stack.length = 0;
    engine.release();
  }
  return { state, demo: true, result: decode(action, lines) };
}

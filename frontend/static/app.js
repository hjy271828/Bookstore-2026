import { icon, cover, escapeHTML as esc } from './art.js';
import { renderReport } from './reports.js';
import { browserDemo, request } from './transport.js';

const $ = selector => document.querySelector(selector);
const app = $('#app');
const dialog = $('#dialog');
const roles = { 0: '游客', 1: '顾客', 3: '员工', 7: '店主' };
const titles = { shelf: '图书书架', stock: '库存管理', accounts: '账户管理', finance: '经营报表', log: '系统日志' };
let state, version, demo, page, busy = false;
let books = [], layout = 'grid', filters, pageNo, toastTimer;

async function api(action, fields = {}) {
  const data = await request(action, fields, version);
  if (data.error) throw new Error(data.error);
  ({ state, version, demo } = data);
  return data.result;
}

function notify(message, error = false) {
  const el = $('#notice');
  el.className = error ? 'error' : 'success';
  el.textContent = message;
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => { el.className = ''; }, error ? 5500 : 3000);
}

async function run(fn) {
  if (busy) return;
  busy = true;
  const error = dialog.open ? dialog.querySelector('.error-text') : $('.auth .error-text');
  if (error) error.textContent = '';
  try {
    await fn();
  } catch (e) {
    const target = dialog.open ? dialog.querySelector('.error-text') : $('.auth .error-text');
    if (target) target.textContent = e.message;
    else if (!state) {
      app.innerHTML = `<section class="loading"><p>${esc(e.message)}</p><button class="outline" data-act="refresh">重新连接</button></section>`;
    } else notify(e.message, true);
  } finally {
    busy = false;
  }
}

const button = (act, text, glyph = '', kind = 'outline', value = '') =>
  `<button type="button" class="${kind}" data-act="${act}" data-value="${esc(value)}">${glyph ? icon(glyph) : ''}${text}</button>`;
const small = (act, glyph, label, active = false) =>
  `<button type="button" class="square${active ? ' active' : ''}" data-act="${act}" aria-label="${label}" title="${label}">${icon(glyph)}</button>`;
const brand = () => `<div class="brand"><img src="/mark.svg" width="40" height="40" alt=""><span>折页书店<small>FOLIO BOOKS</small></span>${demo ? '<b class="tag">演示</b>' : ''}</div>`;
const money = cents => `${cents / 100n}.${String(cents % 100n).padStart(2, '0')}`;
const stock = b => `<span class="stock ${+b.stock ? '' : 'out'}">${+b.stock ? '库存 ' + b.stock + ' 本' : '暂时缺货'}</span>`;
const role = () => roles[state.role];
const manager = () => state.role >= 3;
const owner = () => state.role === 7;

function field(key, label, placeholder = '', value = '', optional = false) {
  const password = ['password', 'old'].includes(key);
  const account = password || key === 'user';
  const amount = ['price', 'cost'].includes(key);
  const glyph = password ? 'lock' : key === 'user' ? 'user' : '';
  const rule = account ? 'pattern="[A-Za-z0-9_]{1,30}" title="1–30 位英文字母、数字或下划线"'
    : key === 'ISBN' || key === 'username' ? `pattern="[!-~]{1,${key === 'ISBN' ? 20 : 30}}" title="请使用不含空格的可见 ASCII 字符"`
    : amount ? 'inputmode="decimal" pattern="[0-9]+([.][0-9]{1,2})?" title="请输入非负金额，最多两位小数"'
    : key === 'quantity' ? 'inputmode="numeric" pattern="[0-9]{1,10}" title="请输入正整数"' : '';
  return `<div class="field"><label for="f-${key}">${label}${optional ? '<span>选填</span>' : ''}</label>
    <div class="input-wrap">${glyph ? icon(glyph) : ''}
      <input id="f-${key}" name="${key}" type="${password ? 'password' : 'text'}"
        ${optional ? '' : 'required'} ${rule} placeholder="${esc(placeholder)}" value="${esc(value)}"
        autocomplete="${key === 'user' ? 'username' : password ? (key === 'old' || label === '密码' ? 'current-password' : 'new-password') : 'off'}">
      ${password ? small('eye', 'eye', '显示密码') : ''}
    </div></div>`;
}

function identity(mode, user = '') {
  const login = mode === 'su';
  return field('user', '账号', login ? '请输入账号' : '1–30 位英文字母、数字或下划线', user)
    + (login ? '' : field('username', '显示名称', '最多 30 个可见 ASCII 字符'))
    + field('password', login ? '密码' : '设置密码', login ? '请输入密码' : '1–30 位字母、数字或下划线', '', login && manager())
    + (login && manager() ? '<p class="muted hint">登录更低权限的账号时可以省略密码。</p>' : '');
}

function auth(register = false, user = '') {
  page = 'auth';
  books = [];
  const action = register ? 'register' : 'su';
  document.title = `${register ? '注册' : '登录'} · 折页书店`;
  app.innerHTML = `<main class="welcome">
    <section class="illustration">${brand()}<img class="shop" src="/shop.svg" alt="红白遮阳棚下的书店橱窗和门前的小猫"></section>
    <section class="login-panel">
      ${button('quit', '退出系统', 'power', 'end-session')}
      <form class="auth">
        <h1>${register ? '注册新账号' : '欢迎回来'}</h1>
        <p>${register ? '已有账号？' : '还没有账号？'} ${button(register ? 'login' : 'register', register ? '去登录' : '注册账号', '', 'link')}</p>
        ${identity(action, user)}
        <div class="error-text" role="alert"></div>
        <button class="primary wide">${register ? '注册账号' : '登录书店'}${icon('arrow')}</button>
        ${demo && !register ? `<div class="sample"><div>演示账号 · 点击填入</div>
          ${['root','staff','reader'].map((id,i) => button('sample', ['店主','员工','顾客'][i] + ' · ' + id, '', 'outline', id)).join('')}</div>` : ''}
        ${browserDemo ? `<div class="demo-note hint">数据仅保存在当前浏览器，请勿使用真实密码。
          ${register ? '' : button('reset-demo', '重置演示数据', '', 'link')}</div>` : ''}
      </form>
    </section></main>`;
  $('.auth').onsubmit = e => {
    e.preventDefault();
    const fields = Object.fromEntries(new FormData(e.target));
    run(async () => {
      await api(action, fields);
      if (register) {
        auth(false, fields.user);
        notify('注册成功，请登录');
      } else await navigate('shelf');
    });
  };
}

function header() {
  const nav = ['shelf', ...(manager() ? ['stock'] : []), 'accounts', ...(owner() ? ['finance', 'log'] : [])];
  return `<header><div class="wrap bar">
    ${brand()}
    <nav>${nav.map(key => button('nav', titles[key], '', page === key ? 'active' : '', key)).join('')}</nav>
    <details class="profile"><summary><span class="avatar">${esc(state.user[0].toUpperCase())}</span>
      <span><b>${esc(state.user)}</b><small>${role()}${state.stack.length > 1 ? ' · 第 ' + state.stack.length + ' 层' : ''}</small></span>${icon('down')}</summary>
      <div class="menu">
        ${button('switch', '切换账号', 'switch')}${button('password', '修改密码', 'lock')}
        ${button('logout', state.stack.length > 1 ? '退出当前账号' : '退出登录', 'exit')}
        ${button('quit', '退出系统', 'power')}
      </div>
    </details></div></header>`;
}

async function navigate(next) {
  if (!state.user) return auth();
  page = next;
  document.title = `${titles[page]} · 折页书店`;
  app.innerHTML = header() + '<main class="wrap content" id="content"></main>';
  window.scrollTo(0, 0);
  if (page === 'shelf' || page === 'stock') {
    filters = { key: '', query: '', tag: '', available: false };
    await loadBooks();
  } else if (page === 'accounts') accounts();
  else await renderReport($('#content'), page, api, run);
}

async function loadBooks() {
  books = await api('show', filters.key && filters.query ? { [filters.key]: filters.query } : {});
  pageNo = 1;
  catalog();
}

function catalog() {
  const isStock = page === 'stock';
  const tags = new Map();
  for (const b of books) {
    for (const tag of b.keyword.split('|').filter(Boolean)) tags.set(tag, (tags.get(tag) || 0) + 1);
  }
  const popular = [...tags.keys()].sort((a, b) => tags.get(b) - tags.get(a)).slice(0, 7);
  if (!popular.includes(filters.tag)) filters.tag = '';
  $('#content').innerHTML = `
    <div class="heading"><h1>${titles[page]}<span id="total"></span></h1>
      ${isStock ? button('new', '选书 / 新建', 'plus', 'primary') :
        `<div class="segment">${small('grid', 'grid', '书封视图', layout === 'grid')}${small('list', 'list', '列表视图', layout === 'list')}</div>`}
    </div>
    <form id="search" class="toolbar">
      <div class="searchbox">
        <select aria-label="检索方式" name="key">
        ${Object.entries({ '': '综合搜索', ISBN: 'ISBN', name: '书名', author: '作者', keyword: '关键词' }).map(([k, label]) =>
          `<option value="${k}" ${k === filters.key ? 'selected' : ''}>${label}</option>`).join('')}
        </select>
        <input type="search" name="query" aria-label="搜索图书" placeholder="${filters.key ? '请输入完整内容，精确查找' : '搜索书名、作者、ISBN 或关键词'}" value="${esc(filters.query)}">
        <button class="square" aria-label="搜索">${icon('search')}</button>
      </div>
      <label class="check"><input type="checkbox" name="available" ${filters.available ? 'checked' : ''}>仅看有货</label>
    </form>
    ${!isStock && popular.length ? `<div class="tags">${['', ...popular].map(t => button('tag', esc(t || '全部'), '', t === filters.tag ? 'active' : '', t)).join('')}</div>` : ''}
    ${isStock ? `<div class="selection">${icon('book')}${state.selected ? `<span>当前选中　<b>${esc(state.selected)}</b></span>
        ${button('edit', '编辑', 'edit', 'link', state.selected)}${button('import', '进货', 'stock', 'link', state.selected)}` : '<span>尚未选书，可从下方列表中选择或按 ISBN 新建。</span>'}</div>` : ''}
    <div id="results"></div>`;
  const form = $('#search');
  form.onsubmit = event => {
    event.preventDefault();
    run(async () => {
      const { key, query } = form.elements;
      const previous = filters;
      filters = { ...filters, key: key.value, query: query.value.trim(), tag: '' };
      try { await loadBooks(); } catch (e) { filters = previous; throw e; }
    });
  };
  form.elements.key.onchange = e => {
    form.elements.query.placeholder = e.target.value ? '请输入完整内容，精确查找' : '搜索书名、作者、ISBN 或关键词';
    form.elements.query.focus();
  };
  form.elements.query.oninput = e => {
    if (form.elements.key.value || filters.key) {
      if (!e.target.value) form.requestSubmit();
      return;
    }
    filters.query = e.target.value.trim();
    pageNo = 1;
    results();
  };
  form.elements.available.onchange = e => { filters.available = e.target.checked; pageNo = 1; results(); };
  results();
}

const bookTitle = b => esc(b.name || '未命名图书');
const buyButton = b => +b.stock ? button('buy', '购买', 'bag', 'purchase', b.ISBN) : '<span class="out">缺货</span>';
function results() {
  const terms = filters.key ? [] : filters.query.toLowerCase().split(/\s+/).filter(Boolean);
  const visible = books.filter(b =>
    (!filters.available || +b.stock) &&
    (!filters.tag || b.keyword.split('|').includes(filters.tag)) &&
    terms.every(term => [b.ISBN, b.author, b.keyword, b.name].some(v => v.toLowerCase().includes(term))));
  $('#total').textContent = `共 ${visible.length} 种`;
  const isStock = page === 'stock';
  pageNo = Math.max(1, Math.min(pageNo, Math.ceil(visible.length / 24)));
  const current = visible.slice((pageNo - 1) * 24, pageNo * 24);
  const result = $('#results');
  if (!visible.length) {
    const empty = !filters.query && !filters.available && !filters.tag;
    result.innerHTML = `<section class="empty">${icon(empty ? 'book' : 'search')}
      <h2>${empty ? '书架上还没有图书' : '没有找到匹配的图书'}</h2>
      ${empty ? (manager() ? button('new', '录入第一本书', 'plus', 'primary') : '请稍后再来看看。') : button('clear', '清除筛选')}</section>`;
    return;
  }
  if (layout === 'grid' && !isStock) {
    result.innerHTML = `<div class="grid">${current.map(b => `
      <article class="book">
        <button class="book-info" data-act="detail" data-value="${esc(b.ISBN)}">
          <span class="display">${cover(b)}</span><b>${bookTitle(b)}</b><span class="muted">${esc(b.author || '作者未填写')}</span>
        </button>
        <div class="price-row"><strong>¥${b.price}</strong>${buyButton(b)}</div>
      </article>`).join('')}</div>`;
  } else {
    result.innerHTML = `<div class="table-wrap"><table class="inventory"><thead><tr>
      <th>图书 / ISBN</th><th>作者</th><th>关键词</th><th>售价</th><th>库存</th><th>操作</th>
    </tr></thead><tbody>${current.map(b => `
      <tr class="${isStock && state.selected === b.ISBN ? 'selected' : ''}">
        <td>${button('detail', `${cover(b)}<span>${bookTitle(b)}<small>${esc(b.ISBN)}</small></span>`, '', 'book-row', b.ISBN)}</td>
        <td data-label="作者">${esc(b.author || '—')}</td><td data-label="关键词">${esc(b.keyword.split('|').join(' / ') || '—')}</td>
        <td data-label="售价">¥${b.price}</td><td data-label="库存" class="${+b.stock ? '' : 'out'}">${b.stock}</td>
        <td><div class="actions">${isStock ? `
          ${state.selected === b.ISBN ? '<span class="muted">已选</span>' : button('select', '选择', '', 'link', b.ISBN)}
          ${button('edit', '编辑', '', 'link', b.ISBN)}${button('import', '进货', '', 'outline', b.ISBN)}` : buyButton(b)}</div></td>
      </tr>`).join('')}</tbody></table></div>`;
  }
  if (visible.length > 24) result.insertAdjacentHTML('beforeend',
    `<div class="pager">${pageNo > 1 ? small('prev', 'left', '上一页') : ''} 第 ${pageNo} / ${Math.ceil(visible.length / 24)} 页 ${pageNo * 24 < visible.length ? small('next', 'right', '下一页') : ''}</div>`);
}

function modal(title, body, submit = '', save, danger = false) {
  $('#notice').className = '';
  dialog.innerHTML = `<form class="modal"><div class="heading"><h2 id="dialog-title">${title}</h2>
    ${small('close', 'close', '关闭')}</div>${body}
    <div class="error-text" role="alert"></div>
    ${submit ? `<footer>${button('close', '取消')}<button class="${danger ? 'danger' : 'primary'}">${submit}</button></footer>` : ''}</form>`;
  dialog.querySelector('form').onsubmit = event => {
    event.preventDefault();
    if (save) run(() => save(Object.fromEntries(new FormData(event.target))));
  };
  if (!dialog.open) dialog.showModal();
  dialog.scrollTop = 0;
  dialog.querySelector('input')?.focus();
}

function done(message) {
  dialog.close();
  notify(message);
}

const summary = b => `<div class="summary">${cover(b)}<div>
  <h3>${bookTitle(b)}</h3><p>${esc(b.author || '作者未填写')}</p>
  <p>ISBN　${esc(b.ISBN)}</p>
  <div class="price-row"><strong>¥${b.price}</strong>${stock(b)}</div></div></div>`;

function detail(book) {
  modal('图书详情', `${summary(book)}
    <p class="muted">关键词　${esc(book.keyword.split('|').join(' / ') || '—')}</p>
    <footer>${manager() ? button('edit', '编辑', 'edit', 'outline', book.ISBN) + button('import', '进货', 'stock', 'outline', book.ISBN) : ''}
    ${+book.stock ? button('buy', '购买', 'bag', 'primary', book.ISBN) : ''}</footer>`);
}

function buy(book) {
  modal('购买图书', `${summary(book)}
    <div class="spread"><label for="qty">购买数量</label>
      <div class="stepper">${small('minus', 'minus', '减少数量')}
      <input id="qty" type="number" min="1" max="${Math.min(+book.stock, 2147483647)}" value="1" required name="quantity">
      ${small('plus', 'plus', '增加数量')}</div></div>
    <div class="spread amount">合计 <strong id="amount"></strong></div>`,
    '确认购买', async fields => {
      const total = await api('buy', { ISBN: book.ISBN, ...fields });
      done(`已购买 ${fields.quantity} 本，合计 ¥${total}`);
      book.stock = String(+book.stock - Number(fields.quantity));
      results();
    });
  const qty = $('#qty');
  qty.oninput = () => {
    $('#amount').textContent = qty.validity.valid
      ? '¥' + money(BigInt(book.price.replace('.', '')) * BigInt(qty.valueAsNumber)) : '—';
    dialog.querySelector('[data-act="minus"]').disabled = !(+qty.value > 1);
    dialog.querySelector('[data-act="plus"]').disabled = !(+qty.value < +qty.max);
  };
  qty.oninput();
}

async function choose(ISBN) {
  if (ISBN !== state.selected) await api('select', { ISBN });
  if (page === 'stock') catalog();
}

function selectBook() {
  modal('选书 / 新建图书', `${field('ISBN', 'ISBN', '最多 20 个可见 ASCII 字符')}
    <p class="hint">已有的 ISBN 将直接选中。新的 ISBN 会立即建立空白图书记录，下一步可补充资料。系统不支持删除图书。</p>`,
    '确认并继续', async ({ ISBN }) => {
      await choose(ISBN);
      filters = { key: '', query: '', tag: '', available: false };
      await loadBooks();
      edit(books.find(b => b.ISBN === ISBN));
    });
}

function edit(book) {
  modal('编辑图书', `
    <div class="columns">${field('ISBN', 'ISBN', '', book.ISBN)}${field('price', '售价（元）', '0.00', book.price)}</div>
    ${field('name', '书名', '输入书名', book.name, !book.name)}
    ${field('author', '作者', '输入作者', book.author, !book.author)}
    ${field('keyword', '关键词', '如 文学|小说', book.keyword, !book.keyword)}
    <p class="hint">书名、作者和关键词各限 60 字，不含空格及英文双引号。多个关键词用 | 分隔，不能重复。</p>`,
    '保存修改', async fields => {
      const changes = {};
      for (const [key, value] of Object.entries(fields)) {
        if (value === book[key]) continue;
        if (['name', 'author', 'keyword'].includes(key) && (/[\s"]/.test(value) || [...value].length > 60)) {
          throw new Error('文字最多 60 字，不能含空格或英文双引号。');
        }
        changes[key] = value;
      }
      if (!Object.keys(changes).length) throw new Error('请先修改图书信息。');
      if (changes.keyword) {
        const parts = changes.keyword.split('|');
        if (parts.includes('') || parts.length !== new Set(parts).size) throw new Error('关键词不能重复或留空。');
      }
      // The backend records the modified fields together in Operation::args.
      const bytes = Object.entries(changes).map(([k, v]) =>
        k + '=' + (k === 'price' ? Math.round(Number(v) * 100) : v) + ' ').join('');
      if (new TextEncoder().encode(bytes).length > 256) throw new Error('本次修改超出后端日志长度，请分几次保存。');
      await choose(book.ISBN);
      await api('modify', changes);
      done('图书资料已保存');
      await loadBooks();
    });
}

function restock(book) {
  modal('图书进货', `${summary(book)}<div class="columns">
    ${field('quantity', '进货数量（本）', '正整数')}
    ${field('cost', '进货总额（元）', '整批采购金额')}</div>`,
    '确认进货', async fields => {
      if (!(Number(fields.cost) > 0)) throw new Error('进货总额必须大于零。');
      await choose(book.ISBN);
      await api('import', fields);
      done(`已入库 ${fields.quantity} 本`);
      await loadBooks();
    });
}

function accounts() {
  const actions = [
    ['switch', '切换账号', 'switch', '保留当前登录和选书状态'],
    ['password', '修改密码', 'lock', owner() ? '可直接重置指定账号的密码' : '使用原密码验证身份'],
    ['register', '注册顾客', 'user', '注册新账号，保持当前登录'],
    ...(manager() ? [['add', '创建账户', 'adduser', owner() ? '创建员工或顾客账号' : '创建顾客账号']] : []),
    ...(owner() ? [['delete', '删除账户', 'delete', '仅可删除未登录的账号']] : []),
  ];
  $('#content').innerHTML = `<div class="heading"><h1>账户管理</h1></div>
    <section class="panel">
      <div class="spread"><h2>当前登录</h2>${button('logout', state.stack.length > 1 ? '返回上一账号' : '退出登录', 'exit')}</div>
      <div class="stack">${state.stack.map((id, i) => `${i ? icon('right') : ''}<b>${esc(id)}${i === state.stack.length - 1 ? ' · ' + role() : ''}</b>`).join('')}</div>
      <p class="muted">切换账号会新增一层登录。退出当前账号时，会恢复上一层的身份和选书。请勿将尚有其他登录层的设备交给他人。</p>
    </section>
    <div class="account-grid">${actions.map(([key, name, glyph, hint]) =>
      button(key, `<span><b>${name}</b><small>${hint}</small></span>${icon('right')}`, glyph, 'account-action')).join('')}</div>
    ${button('quit', '退出系统', 'power', 'link')}`;
}

function accountForm(action) {
  const modes = {
    switch: ['切换账号', 'su', '登录', () => identity('su')],
    register: ['注册顾客', 'register', '注册', () => identity('register')],
    add: ['创建账户', 'useradd', '创建', () => `${identity('useradd')}
      <div class="field"><label for="role">身份</label><select id="role" name="role">
        <option value="1">顾客</option>${owner() ? '<option value="3">员工</option>' : ''}</select></div>`],
    delete: ['删除账户', 'delete', '确认删除', () => `${field('user', '待删除账号', '请输入账号')}
      <p class="hint">删除后无法恢复。请检查账号，并确保它已经退出所有登录层。</p>`],
    password: ['修改密码', 'passwd', '保存密码', () => field('user', '账号', '', state.user)
      + field('old', '原密码', owner() ? '店主可以不填' : '请输入原密码', '', owner())
      + field('password', '新密码', '1–30 位字母、数字或下划线')],
    quit: ['退出系统', 'quit', '确认退出', () => '<p>将结束本次书店会话并退出所有登录账号。已保存的数据会保留。</p>']
  };
  const [label, cmd, submit, body] = modes[action];
  modal(label, body(), submit, async fields => {
    await api(cmd, fields);
    if (action === 'quit') {
      dialog.close();
      books = [];
      document.title = '已退出 · 折页书店';
      app.innerHTML = `<main class="loading"><img src="/mark.svg" width="52" alt="">
        <h1>已退出书店</h1><p>现在可以关闭此页面。</p>${button('refresh', '重新进入', 'arrow', 'primary')}</main>`;
      return;
    }
    done(label + '成功');
    if (action === 'switch') await navigate('shelf');
  }, action === 'delete');
}

async function act(btn) {
  const { act, value } = btn.dataset;
  if (act === 'close') return dialog.close();
  if (act === 'refresh') return location.reload();
  if (act === 'eye') {
    const input = btn.previousElementSibling;
    const show = input.type === 'password';
    input.type = show ? 'text' : 'password';
    btn.innerHTML = icon(show ? 'hidden' : 'eye');
    btn.title = btn.ariaLabel = show ? '隐藏密码' : '显示密码';
    return;
  }
  if (act === 'sample') {
    $('#f-user').value = value;
    $('#f-password').value = value === 'root' ? 'sjtu' : 'demo';
    return;
  }
  if (browserDemo && act === 'reset-demo') {
    return modal('重置演示数据', '<p>将清除本浏览器在此网站创建的账号、图书和交易记录，恢复初始示例。此操作无法撤销。</p>',
      '确认重置', async () => {
        await api('reset-demo');
        done('已恢复初始演示数据');
        auth();
      }, true);
  }
  if (page === 'auth' && act !== 'quit') return auth(act === 'register');
  if (act === 'nav') return navigate(value);
  if (act === 'logout') {
    await api('logout');
    notify(state.user ? '已返回账号 ' + state.user : '已退出登录');
    return navigate('shelf');
  }
  if (['register','password','switch','add','delete','quit'].includes(act)) return accountForm(act);
  if (act === 'clear') return navigate(page);
  if (act === 'new') return selectBook();
  if (act === 'tag') { filters.tag = value; pageNo = 1; return catalog(); }
  if (act === 'list' || act === 'grid') { layout = act; return catalog(); }
  if (act === 'next' || act === 'prev') {
    pageNo += act === 'next' ? 1 : -1;
    results();
    window.scrollTo(0, 0);
    return;
  }
  if (act === 'minus' || act === 'plus') {
    const qty = $('#qty');
    if (act === 'minus') qty.stepDown(); else qty.stepUp();
    return qty.oninput();
  }
  if (act === 'select') return choose(value);
  let book = books.find(b => b.ISBN === value);
  if (!book) [book] = await api('show', { ISBN: value });
  if (!book) throw new Error('没有找到该图书。');
  ({ detail, buy, edit, import: restock })[act](book);
}

document.addEventListener('click', event => {
  const profile = $('.profile');
  const btn = event.target.closest('[data-act]');
  if (profile && (btn || !profile.contains(event.target))) profile.open = false;
  if (btn) run(() => act(btn));
});
document.addEventListener('keydown', event => {
  if (event.key === 'Escape' && $('.profile')) $('.profile').open = false;
});
dialog.addEventListener('cancel', event => { if (busy) event.preventDefault(); });
dialog.addEventListener('close', () => { if (!dialog.open) dialog.replaceChildren(); });
run(async () => { await api('state'); await navigate('shelf'); });

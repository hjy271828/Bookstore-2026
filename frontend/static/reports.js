import { escapeHTML as esc, icon } from './art.js';

const labels = {
  su: '登录', logout: '退出登录', register: '注册', useradd: '创建账户', passwd: '修改密码',
  delete: '删除账户', select: '选书', modify: '编辑图书', buy: '购买', import: '进货',
  show: '查询图书', 'show finance': '查询收支', 'report employee': '员工报表',
  'report finance': '财务报表', log: '系统日志', unknown: '无效指令'
};
const status = value => value === 'SUCCESS' ? '<span class="ok">成功</span>' : '<span class="out">失败</span>';
const table = (headers, rows) => rows.length ? `<div class="table-wrap"><table>
  <thead><tr>${headers.map(s => `<th>${s}</th>`).join('')}</tr></thead>
  <tbody>${rows.map(row => `<tr>${row.map((cell, i) => `<td data-label="${headers[i]}">${cell}</td>`).join('')}</tr>`).join('')}</tbody>
  </table></div>` : '<p class="empty">暂无符合条件的记录</p>';
const metrics = items => `<div class="metrics">${items.map(([key, value]) => `<div>${key}<strong>${value}</strong></div>`).join('')}</div>`;

function paged(el, headers, rows, page = 1) {
  const last = Math.ceil(rows.length / 30);
  el.innerHTML = table(headers, rows.slice((page - 1) * 30, page * 30));
  if (last <= 1) return;
  el.insertAdjacentHTML('beforeend', `<div class="pager"><button class="square" aria-label="上一页" ${page === 1 ? 'disabled' : ''}>${icon('left')}</button>
    第 ${page} / ${last} 页 <button class="square" aria-label="下一页" ${page === last ? 'disabled' : ''}>${icon('right')}</button></div>`);
  el.querySelectorAll('button').forEach((btn, index) => {
    btn.onclick = () => {
      paged(el, headers, rows, index ? page + 1 : page - 1);
      el.scrollIntoView();
    };
  });
}

function net(income, expense) {
  const balance = BigInt(income.replace('.', '')) - BigInt(expense.replace('.', ''));
  const digits = String(balance < 0 ? -balance : balance).padStart(3, '0');
  return (balance < 0 ? '−' : '') + '¥' + digits.slice(0, -2) + '.' + digits.slice(-2);
}

async function finance(el, api, run) {
  const rows = await api('transactions');
  el.innerHTML = `<form class="toolbar report-form">
    <label>最近 <input name="count" type="text" inputmode="numeric" pattern="[0-9]{1,10}" placeholder="全部"> 笔</label>
    <button class="outline">查询收支</button><span class="muted">历史共 ${rows.length} 笔</span>
    </form><section id="balance"></section>
    <div class="toolbar"><h2>交易明细</h2><select aria-label="交易类型">
      <option value="">全部交易</option><option value="BUY">销售</option><option value="IMPORT">进货</option>
    </select></div><div id="details"></div>`;
  const form = el.querySelector('form');
  const filter = el.querySelector('select');
  async function query() {
    const count = form.elements.count.value;
    const [income, expense] = await api('finance', { count });
    const recent = count === '' ? rows : rows.slice(rows.length - Number(count));
    const sales = recent.filter(row => row[2] === 'BUY').length;
    el.querySelector('#balance').innerHTML = metrics([
      ['销售收入', income ? '¥' + income : '—'], ['进货支出', expense ? '¥' + expense : '—'],
      ['净现金流', income ? net(income, expense) : '—'],
      ['统计笔数', `${recent.length}<small>销售 ${sales} 笔 · 进货 ${recent.length - sales} 笔</small>`]
    ]);
    filter.onchange = () => paged(el.querySelector('#details'),
      ['流水号', '操作人', '类型', 'ISBN', '数量', '收入', '支出'],
      recent.filter(r => !filter.value || r[2] === filter.value).map(([id, user, type, isbn, qty, plus, minus]) =>
        [id, esc(user), type === 'BUY' ? '销售' : '进货', esc(isbn), qty, type === 'BUY' ? '¥' + plus : '—', type === 'BUY' ? '—' : '¥' + minus]));
    filter.onchange();
  }
  form.onsubmit = event => { event.preventDefault(); run(query); };
  await query();
}

const fields = {
  name: '书名', author: '作者', keyword: '关键词', price: '售价', username: '显示名称',
  privilege: '权限', quantity: '数量', cost: '进货总额', count: '笔数', filter: '查询方式'
};
function details(args) {
  if (!args) return '—';
  return args.split(' ').map(pair => {
    const pos = pair.indexOf('=');
    if (pos < 0) return esc(pair);
    const key = pair.slice(0, pos);
    let value = pair.slice(pos + 1);
    if (key === 'price') value = '¥' + (Number(value) / 100).toFixed(2);
    if (key === 'cost') value = '¥' + value;
    if (key === 'filter') value = fields[value] || value;
    if (['filter', 'count'].includes(key) && value === 'all') value = '全部';
    return esc(fields[key] || key) + ' ' + esc(value);
  }).join(' · ');
}

function operation(row) {
  const [number, user, name, target, result, args] = row;
  return [esc(number), esc(user), labels[name] || esc(name), esc(target || '—'), status(result), details(args)];
}
const headers = ['操作号', '操作人', '操作', '对象', '结果', '参数'];

async function employees(el, api) {
  const { summary, rows } = await api('employees');
  el.innerHTML = `<h2>员工汇总</h2>
    ${table(['员工账号', '操作总数', '成功', '失败', '购买', '进货', '编辑'], summary.map(r => r.map(esc)))}
    <div class="toolbar"><h2>操作明细</h2><select aria-label="员工账号"><option value="">全部员工</option>
    ${summary.map(([user]) => `<option>${esc(user)}</option>`).join('')}</select></div>
    <div id="details"></div>`;
  const filter = el.querySelector('select');
  rows.sort((a, b) => Number(a[0]) - Number(b[0]));
  filter.onchange = () => paged(el.querySelector('#details'), headers,
    rows.filter(r => !filter.value || r[1] === filter.value).map(operation));
  filter.onchange();
}

async function logs(el, api) {
  const rows = await api('log');
  const failed = rows.filter(r => r.status === 'FAILED').length;
  const transactions = rows.filter(r => r.Transaction);
  el.innerHTML = metrics([['操作总数', rows.length], ['成功', rows.length - failed], ['失败', failed],
    ['交易笔数', transactions.length + '<small>累计收支 ' + esc(transactions.at(-1)?.Cumulative || '+ 0.00 - 0.00') + '</small>']]) + `
    <div class="toolbar">
      <input type="search" placeholder="搜索账号、操作或对象" aria-label="搜索日志">
      <select aria-label="操作结果"><option value="">全部记录</option><option value="SUCCESS">成功</option><option value="FAILED">失败</option><option value="money">交易记录</option></select>
    </div><div id="details"></div>`;
  const search = el.querySelector('input');
  const filter = el.querySelector('select');
  rows.reverse();
  filter.onchange = search.oninput = () => {
    const term = search.value.trim().toLowerCase();
    const visible = rows.filter(r => (!filter.value || (filter.value === 'money' ? r.Transaction : r.status === filter.value))
      && [r.user, r.Target, r.name, labels[r.name], r.Details].join(' ').toLowerCase().includes(term));
    paged(el.querySelector('#details'), [...headers, '交易 / 累计收支'], visible.map(r => {
      const row = operation([r.number, r.user, r.name, r.Target, r.status, r.Details]);
      row[1] += `<small>${['游客','顾客','','员工','','','','店主'][r.role]}</small>`;
      row[2] += `<small>${esc(r.name)}</small>`;
      row.push(r.Transaction ? esc(r.Transaction.replace('EXPENSE', '支出').replace('INCOME', '收入'))
        + `<small>${esc(r.Cumulative)}</small>` : '—');
      return row;
    }));
  };
  filter.onchange();
}

export async function renderReport(el, page, api, run) {
  const log = page === 'log';
  el.innerHTML = `<div class="heading"><h1>${log ? '系统日志' : '经营报表'}</h1>
    ${log ? '' : '<div class="segment"><button class="active">财务报表</button><button>员工报表</button></div>'}
    </div><section class="reports"></section>`;
  const body = el.querySelector('.reports');
  el.querySelectorAll('.segment button').forEach((button, index) => {
    button.onclick = () => run(async () => {
      await (index ? employees : finance)(body, api, run);
      el.querySelector('.active').classList.remove('active');
      button.classList.add('active');
    });
  });
  await (log ? logs : finance)(body, api, run);
}

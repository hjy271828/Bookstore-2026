// The Pages build supplies its own transport with the same interface.
export const browserDemo = false;

export async function request(action, fields, version) {
  try {
    const response = await fetch('/api', {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ action, fields, version })
    });
    return await response.json();
  } catch {
    throw new Error('连接已中断，请检查本地服务并刷新页面核对操作结果。');
  }
}

const paths = {
  user: '<circle cx="12" cy="7" r="4"/><path d="M4 21v-2a8 6 0 0 1 16 0v2"/>',
  lock: '<rect x="4.5" y="10" width="15" height="11" rx="2"/><path d="M8 10V7a4 4 0 0 1 8 0v3m-4 5v2"/>',
  eye: '<path d="M2 12Q12-3 22 12 12 27 2 12Z"/><circle cx="12" cy="12" r="3"/>',
  hidden: '<path d="M3 3l18 18M9 5.3q7-2 13 6.7l-3 4M5 8l-3 4q6 9 14 6"/>',
  arrow: '<path d="M4 12h16m-6-6 6 6-6 6"/>',
  left: '<path d="m15 6-6 6 6 6"/>',
  right: '<path d="m9 6 6 6-6 6"/>',
  down: '<path d="m6 9 6 6 6-6"/>',
  plus: '<path d="M12 4v16M4 12h16"/>',
  minus: '<path d="M4 12h16"/>',
  close: '<path d="M5 5l14 14M19 5 5 19"/>',
  search: '<circle cx="10.5" cy="10.5" r="7"/><path d="m16 16 5 5"/>',
  exit: '<path d="M10 4H4v16h6m-1-8h12m-5-5 5 5-5 5"/>',
  switch: '<path d="M3 7h17l-4-4m5 14H4l4 4"/>',
  adduser: '<circle cx="9" cy="7" r="4"/><path d="M2 21v-1a7 6 0 0 1 14 0v1m0-12h6m-3-3v6"/>',
  bag: '<path d="M4 7.5h16l1 13H3zM8.5 10V6a3.5 3.5 0 0 1 7 0v4"/>',
  book: '<path d="M12 6q-4-3-10-2v15q6-1 10 2 4-3 10-2V4q-6-1-10 2v15"/>',
  stock: '<path d="M3 7l9-5 9 5v10l-9 5-9-5zm0 0 9 5 9-5m-9 5v10M7.5 4.5l9 5V13"/>',
  edit: '<path d="m3 21 5-1L21 7l-4-4L4 16zm11-15 4 4"/>',
  grid: '<path d="M3 3h7v7H3zm11 0h7v7h-7zM3 14h7v7H3zm11 0h7v7h-7z"/>',
  list: '<path d="M8 5h13M8 12h13M8 19h13M3 5h1m-1 7h1m-1 7h1"/>',
  delete: '<path d="M3 6h18m-12 0V3h6v3M5 6l1 15h12l1-15M10 10v7m4-7v7"/>',
  check: '<path d="m4 12 5 5 11-11"/>',
  power: '<path d="M12 2v10M6 5a9 9 0 1 0 12 0"/>',
  save: '<path d="M12 3v12m-5-5 5 5 5-5M4 16v5h16v-5"/>',
};
export const icon = name => `<svg class="icon" aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round">${paths[name]}</svg>`;

export const escapeHTML = value => String(value).replace(/[&<>"']/g, ch => ({
  '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;'
})[ch]);

// Local, typographic covers derived from the book, with no external image requests.
const palettes = [
  ['#e6dfbf','#244845','#c65530','#769383'],
  ['#994431','#fff0d2','#edc58e','#662f2b'],
  ['#c4d4ca','#1e414b','#dc623d','#7397a0'],
  ['#223e4b','#f6e4bc','#efa04b','#437280'],
  ['#edd3ac','#593b27','#c44523','#d99155'],
  ['#2d5747','#f8e8bf','#e6bb70','#74916f'],
  ['#f3e5cd','#252e40','#c46152','#8393a1'],
  ['#d9a34a','#493224','#f9e1a9','#b34928'],
];
const designs = [
  '<circle cx="103" cy="101" r="24" fill="ACC"/><path d="M0 163Q25 126 52 138T99 128Q125 104 160 118V220H0" fill="MID"/><path d="M0 172q41-36 83-10t77-15v73H0" fill="INK"/><path d="M30 125q7-3 11 4 1-8 10-9m5-12q3-2 7 2 1-5 6-5" fill="none" stroke="INK" stroke-width="1.4"/>',
  '<circle cx="81" cy="144" r="52" fill="MID"/><circle cx="81" cy="144" r="37" fill="BG"/><circle cx="81" cy="144" r="25" fill="ACC"/><path d="m26 186 111-85m-75 98 39-111M18 145h126" fill="none" stroke="INK"/>',
  '<path d="M16 220q0-70 26-122 17 47-26 122m20 0q0-69 69-126-7 64-69 126m21 0q19-58 87-78-17 60-87 78" fill="MID"/><path d="M26 220q44-62 87-97M27 220Q21 138 81 91m-50 129q43-43 111-42" fill="none" stroke="INK" stroke-width="2"/><circle cx="126" cy="104" r="14" fill="ACC"/>',
  '<path d="M0 127h160v93H0z" fill="MID"/><circle cx="80" cy="127" r="36" fill="ACC"/><path d="M0 133h160M0 139h160M0 147h160M0 157h160M0 169h160M0 184h160M0 201h160" stroke="BG" stroke-width="3"/><path d="m17 186 47-15 42 14 54-10v45H0v-32" fill="INK"/>',
  '<path d="M64 208V97h72v111z" fill="MID"/><path d="M32 208V134a32 32 0 1 1 64 0v74z" fill="ACC"/><path d="M47 208v-70a17 17 0 1 1 34 0v70z" fill="BG"/><path d="M90 97v111m6-111v111m6-111v111m6-111v111m6-111v111m6-111v111" stroke="INK" fill="none"/>',
];
export function cover(book) {
  let hash = 0;
  for (const char of book.ISBN) hash = (hash * 31 + char.charCodeAt(0)) >>> 0;
  const [bg, ink, accent, mid] = palettes[hash % palettes.length];
  const art = designs[(hash >>> 4) % designs.length].replaceAll('ACC', accent)
    .replaceAll('INK', ink).replaceAll('MID', mid).replaceAll('BG', bg);
  const title = [...(book.name || book.ISBN)];
  const size = title.length <= 4 ? 24 : title.length <= 7 ? 17 : 13;
  const line = (chars, y, font) => `<text x="84" y="${y}" font-size="${font}" letter-spacing="1" fill="${ink}" text-anchor="middle">${escapeHTML(chars.join(''))}</text>`;
  return `<span class="cover" aria-hidden="true"><svg viewBox="0 0 160 220">
    <path fill="${bg}" d="M0 0h160v220H0z"/>${art}
    <path stroke="${ink}" opacity=".45" d="M22 17h123"/>
    ${line(title.slice(0, 9), 50, size)}
    ${title.length > 9 ? line(title.slice(9, 18), 69, size) : line([...book.author].slice(0, 12), 71, 9)}
    </svg></span>`;
}

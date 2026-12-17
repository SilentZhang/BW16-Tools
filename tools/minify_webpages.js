#!/usr/bin/env node
/*
 * 编译前压缩 WebPages 头文件中的 PROGMEM HTML 字符串。
 * 仅修改传给脚本的目录（构建时使用临时副本），不影响仓库里的可读源码。
 * 用法: node tools/minify_webpages.js <目录>
 */
const fs = require('fs');
const path = require('path');

function isIdChar(ch) {
  return /[A-Za-z0-9_$]/.test(ch);
}

function minifyCss(css) {
  let out = '';
  let i = 0;
  let quote = null;
  while (i < css.length) {
    const ch = css[i];
    if (quote) {
      out += ch;
      if (ch === '\\') { out += css[++i] || ''; }
      else if (ch === quote) { quote = null; }
      i++;
      continue;
    }
    if (ch === '"' || ch === "'") {
      quote = ch;
      out += ch;
      i++;
      continue;
    }
    if (ch === '/' && css[i + 1] === '*') {
      i += 2;
      while (i < css.length && !(css[i] === '*' && css[i + 1] === '/')) i++;
      i += 2;
      continue;
    }
    if (/\s/.test(ch)) {
      while (i < css.length && /\s/.test(css[i])) i++;
      const prev = out[out.length - 1] || '';
      const next = css[i] || '';
      if (!prev || !next) continue;
      // 标点周围不需要空格；其他位置保留一个空格避免 token 粘连
      if (/[{}:;,]/.test(prev) || /[{}:;,]/.test(next)) continue;
      if (isIdChar(prev) && isIdChar(next)) out += ' ';
      else if (/[)>]/.test(prev) && /[.#*[:a-zA-Z]/.test(next)) out += ' ';
      else if (/[.#*a-zA-Z\]]/.test(prev) && /[.#*[]/.test(next)) out += ' ';
      else out += ' ';
      continue;
    }
    out += ch;
    i++;
  }
  // 去掉字符串外的标点旁空格（CSS 中无特殊 content 场景）
  out = out.replace(/\s*([{};,])\s*/g, '$1');
  out = out.replace(/:\s+/g, ':');
  return out;
}

function isRegexStart(out) {
  const s = out.replace(/\s+$/, '');
  if (!s) return true;
  const ch = s[s.length - 1];
  if ('(,=:[!&|?{};+-*%~^<>'.includes(ch)) return true;
  if (/(^|[^A-Za-z0-9_$])(return|typeof|case|in|of|new|delete|void|throw|instanceof|do|else|yield|await)$/.test(s)) return true;
  return false;
}

function minifyJs(src) {
  let out = '';
  let i = 0;
  while (i < src.length) {
    const ch = src[i];

    // 字符串 / 模板字符串
    if (ch === '"' || ch === "'" || ch === '`') {
      const quote = ch;
      out += ch;
      i++;
      while (i < src.length) {
        const c = src[i];
        out += c;
        i++;
        if (c === '\\') {
          if (i < src.length) { out += src[i]; i++; }
          continue;
        }
        if (c === quote) break;
      }
      continue;
    }

    // 行注释
    if (ch === '/' && src[i + 1] === '/') {
      i += 2;
      while (i < src.length && src[i] !== '\n' && src[i] !== '\r') i++;
      continue;
    }
    // 块注释
    if (ch === '/' && src[i + 1] === '*') {
      i += 2;
      while (i < src.length && !(src[i] === '*' && src[i + 1] === '/')) i++;
      i += 2;
      continue;
    }

    // 正则字面量
    if (ch === '/' && isRegexStart(out)) {
      out += ch;
      i++;
      let inClass = false;
      while (i < src.length) {
        const c = src[i];
        out += c;
        i++;
        if (c === '\\') {
          if (i < src.length) { out += src[i]; i++; }
          continue;
        }
        if (c === '[') inClass = true;
        else if (c === ']') inClass = false;
        else if (c === '/' && !inClass) break;
      }
      while (i < src.length && /[a-zA-Z]/.test(src[i])) { out += src[i]; i++; }
      continue;
    }

    // 空白/换行
    if (/\s/.test(ch)) {
      const start = i;
      while (i < src.length && /\s/.test(src[i])) i++;
      const hadNewline = /[\r\n]/.test(src.slice(start, i));
      const prev = out[out.length - 1] || '';
      const next = src[i] || '';
      if (!prev || !next) continue;

      // 换行敏感关键字后保留换行，避免 ASI 语义变化
      const keywordMatch = out.match(/(?:^|[^A-Za-z0-9_$])(return|throw|break|continue|yield)$/);
      if (keywordMatch && hadNewline) {
        if (keywordMatch[1] === 'return' || keywordMatch[1] === 'throw') out += '\n';
        else out += ';';
        continue;
      }
      if (isIdChar(prev) && isIdChar(next)) { out += ' '; continue; }
      if ((prev === '+' && next === '+') || (prev === '-' && next === '-')) out += ' ';
      else if (prev === '/' && (next === '/' || next === '*')) out += ' ';
      continue;
    }

    out += ch;
    i++;
  }
  return out;
}

function minifyHtmlText(s) {
  if (!s) return '';
  if (/^\s+$/.test(s)) return '';
  let r = s.replace(/\s+/g, ' ');
  if (/^\s*\n/.test(s)) r = r.replace(/^ /, '');
  if (/\n\s*$/.test(s)) r = r.replace(/ $/, '');
  return r;
}

function minifyHtml(html) {
  let out = '';
  let i = 0;
  const lower = html.toLowerCase();
  while (i < html.length) {
    const lt = html.indexOf('<', i);
    if (lt < 0) {
      out += minifyHtmlText(html.slice(i));
      break;
    }
    out += minifyHtmlText(html.slice(i, lt));

    if (lower.startsWith('<script', lt)) {
      const openEnd = html.indexOf('>', lt);
      const close = lower.indexOf('</script>', openEnd + 1);
      if (openEnd >= 0 && close >= 0) {
        out += html.slice(lt, openEnd + 1);
        out += minifyJs(html.slice(openEnd + 1, close));
        out += '</script>';
        i = close + '</script>'.length;
        continue;
      }
    }
    if (lower.startsWith('<style', lt)) {
      const openEnd = html.indexOf('>', lt);
      const close = lower.indexOf('</style>', openEnd + 1);
      if (openEnd >= 0 && close >= 0) {
        out += html.slice(lt, openEnd + 1);
        out += minifyCss(html.slice(openEnd + 1, close));
        out += '</style>';
        i = close + '</style>'.length;
        continue;
      }
    }

    // 普通标签：保留属性与引号内内容
    let j = lt + 1;
    let quote = null;
    while (j < html.length) {
      const ch = html[j];
      if (quote) {
        if (ch === quote) quote = null;
      } else if (ch === '"' || ch === "'") {
        quote = ch;
      } else if (ch === '>') {
        break;
      }
      j++;
    }
    if (j >= html.length) {
      out += minifyHtmlText(html.slice(lt));
      break;
    }
    out += html.slice(lt, j + 1);
    i = j + 1;
  }
  return out;
}

function processFile(file) {
  const src = fs.readFileSync(file, 'utf8');
  const re = /R"rawliteral\(([\s\S]*?)\)rawliteral"/g;
  let changed = false;
  const dst = src.replace(re, (m, content) => {
    changed = true;
    return 'R"rawliteral(' + minifyHtml(content) + ')rawliteral"';
  });
  if (changed && dst !== src) {
    fs.writeFileSync(file, dst, 'utf8');
    const saved = Buffer.byteLength(src, 'utf8') - Buffer.byteLength(dst, 'utf8');
    console.log(`[minify] ${path.basename(file)}: ${Buffer.byteLength(dst, 'utf8')} bytes (saved ${saved})`);
  }
}

const dir = process.argv[2];
if (!dir) {
  console.error('Usage: node minify_webpages.js <WebPages dir>');
  process.exit(1);
}
for (const name of fs.readdirSync(dir)) {
  if (!name.toLowerCase().endsWith('.h')) continue;
  processFile(path.join(dir, name));
}

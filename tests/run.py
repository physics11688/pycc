#!/usr/bin/env python3
"""pycc のテスト (Windows / macOS / Linux)
ok/*.c と examples/*.c : 出力が .out (Linux の gcc で作った正解) と同じか調べる。gcc --update で .out を作り直せる
ng/*.c : 最終行「// 期待: ...」がメッセージに出るか、「直した例」のとおりに直すとその間違いが消えるか調べる"""
import glob, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
here = os.path.dirname(os.path.abspath(__file__))
pycc = [sys.executable, os.path.join(here, '..', 'pycc.py')]
def run(cmd, inp=b''):
    r = subprocess.run(cmd, input=inp, stdout=subprocess.PIPE, stderr=subprocess.PIPE, cwd=here, env=dict(os.environ, NO_COLOR='1'), timeout=120)
    return r.returncode, r.stdout, r.stderr.decode('utf-8', 'replace')

def check_ok(f):
    """正解と同じ結果になるか。1 行目は終了コード"""
    inp = open(f[:-2] + '.in', 'rb').read() if os.path.exists(f[:-2] + '.in') else b''
    if '--update' in sys.argv:
        with tempfile.TemporaryDirectory() as d:
            exe = os.path.join(d, 'a')
            subprocess.check_call(['gcc', '-w', '-fwrapv', '-fsigned-char', '-o', exe, f, '-lm'])
            code, out, _ = run([exe], inp)
        open(answer(f), 'wb').write(b'%d\n' % code + out)
    want = open(answer(f), 'rb').read().replace(b'\r\n', b'\n')
    code, out, err = run(pycc + [f], inp)
    return want == b'%d\n' % code + out and 'エラー' not in err, err[-700:]

def answer(f):
    return os.path.join(here, 'out', os.path.basename(f)[:-2] + '.out')

def check_ng(f):
    """期待したメッセージと、正しい直し方が出るか"""
    src = open(f, encoding='utf-8').read()
    want = src.rsplit('// 期待: ', 1)[1].strip()
    code, _, err = run(pycc + [f])
    ok = want in err and 'Traceback' not in err and (code == 0) == os.path.basename(f).startswith('w_')
    if not ok: return False, '期待: %s\n%s' % (want, err[-700:])
    top, fix = re.search('1行目に足す: (.*)', err), re.search('直した例: (.*)', err)
    if top: src = top.group(1).strip() + '\n' + src
    elif fix:
        ls = src.split('\n')
        ls[int(re.search(r'(\d+)行目:', err).group(1)) - 1] = fix.group(1).strip()
        src = '\n'.join(ls)
    else: return True, ''
    msg = re.search(r'\] .*?行目: (.*)', err).group(1)
    with tempfile.TemporaryDirectory() as d:
        g = os.path.join(d, 'fixed.c')
        open(g, 'w', encoding='utf-8').write(src)
        err2 = run(pycc + ['--check', g])[2]
    return msg.strip() not in err2, '直した例で直らない: ' + (fix or top).group() + '\n' + err2[-500:]

jobs = [(check_ng, f) for f in sorted(glob.glob(here + '/ng/*.c'))]
fs = sorted(glob.glob(here + '/ok/*.c') + glob.glob(here + '/../examples/*.c'))
jobs += [(check_ok, f) for f in fs if re.search(r'main\(', x := open(f, encoding='utf-8').read()) and 'rand(' not in x]   # 乱数の列は環境ごとに違う
with ThreadPoolExecutor(os.cpu_count() or 2) as ex: res = list(ex.map(lambda j: j[0](j[1]), jobs))
bad = 0
sys.stdout.reconfigure(encoding='utf-8')
for (_, f), (ok, msg) in zip(jobs, res):
    if not ok:
        bad += 1
        print('NG', os.path.relpath(f, here), msg)
print('%d 件中 %d 件失敗' % (len(jobs), bad))
# エディタ用の JSON
import json
src = open(here + '/ng/scanfamp.c', encoding='utf-8').read()
d = json.loads(run(pycc + ['--json', here + '/ng/scanfamp.c'])[1].decode('utf-8'))
with tempfile.TemporaryDirectory() as tmp:
    rep = os.path.join(tmp, 'r.json')
    run(pycc + ['--live', '--report', rep, here + '/ng/oob.c'])
    e = json.load(open(rep, encoding='utf-8'))
if not (len(d) == 1 and d[0]['line'] == 4 and d[0]['fix'] == {'line': 4, 'code': '    scanf("%d", &x);'} and src.split('\n')[3][d[0]['column'] - 1:][:d[0]['length']] == 'x'
        and e[0]['line'] == 6 and 'i = 3' in e[0]['values']):
    bad += 1
    print('NG json', d, e)
sys.exit(bool(bad))

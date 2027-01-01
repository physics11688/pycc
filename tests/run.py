#!/usr/bin/env python3
"""pycc のテスト。
ok/*.c : gcc があれば、gcc で作った実行ファイルと出力・終了コードを比べる。../examples も対象
ng/*.c : 最終行「// 期待: ...」の文字列がメッセージに出るか調べる (w_ で始まるものは注意だけで実行は続く)"""
import glob, os, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
here = os.path.dirname(os.path.abspath(__file__))
pycc = [sys.executable, os.path.join(here, '..', 'pycc.py')]
def run(cmd, inp=b''):
    r = subprocess.run(cmd, input=inp, stdout=subprocess.PIPE, stderr=subprocess.PIPE, cwd=here, timeout=120)
    return r.returncode, r.stdout, r.stderr.decode('utf-8', 'replace')

def check_ok(f):
    """gcc と同じ結果になるか"""
    inp = open(f[:-2] + '.in', 'rb').read() if os.path.exists(f[:-2] + '.in') else b''
    with tempfile.TemporaryDirectory() as d:
        exe = os.path.join(d, 'a')
        subprocess.check_call(['gcc', '-w', '-fwrapv', '-fsigned-char', '-o', exe, f, '-lm'])
        want, got = run([exe], inp), run(pycc + [f], inp)
    return want[:2] == got[:2] and 'エラー' not in got[2], got[2][:500]

def check_ng(f):
    """期待したメッセージが出るか"""
    want = open(f, encoding='utf-8').read().rsplit('// 期待: ', 1)[1].strip()
    code, _, err = run(pycc + [f])
    ok = want in err and 'Traceback' not in err and (code == 0) == os.path.basename(f).startswith('w_')
    return ok, '期待: %s\n%s' % (want, err[-700:])

jobs = [(check_ng, f) for f in sorted(glob.glob(here + '/ng/*.c'))]
if shutil.which('gcc'):
    fs = sorted(glob.glob(here + '/ok/*.c') + glob.glob(here + '/../examples/*.c'))
    jobs += [(check_ok, f) for f in fs if re.search(r'main\(', x := open(f, encoding='utf-8').read()) and 'rand(' not in x]   # 乱数の列は環境ごとに違う
else: print('gcc がないので ok/ と examples/ の比較は省略します')
with ThreadPoolExecutor(os.cpu_count() or 2) as ex: res = list(ex.map(lambda j: j[0](j[1]), jobs))
bad = 0
for (_, f), (ok, msg) in zip(jobs, res):
    if not ok:
        bad += 1
        print('NG', os.path.relpath(f, here), msg)
print('%d 件中 %d 件失敗' % (len(jobs), bad))
sys.exit(bool(bad))

#!/usr/bin/env python3
"""ランダムな式を作り、gcc と pycc の計算結果を比べる。 使い方: python3 tests/fuzz.py [シード] [式の数]"""
import os, random, subprocess, sys, tempfile
seed, n = [int(x) for x in (sys.argv[1:] + ['1', '300'][len(sys.argv) - 1:])]
R = random.Random(seed)
TY = ['char', 'unsigned char', 'short', 'unsigned short', 'int', 'unsigned', 'long', 'unsigned long']
V = [('v%d' % i, t) for i, t in enumerate(TY + TY)]
def ex(d):
    if d == 0 or R.random() < .1:
        if R.random() < .6: return R.choice(V)[0]
        return R.choice(['%d', '%d', '%dU', '%dL', '(-%d)']) % R.choice([0, 1, 2, 3, 7, 100, 255, 65535, 2147483647, R.randrange(1 << 31)])
    k = R.random()
    a = ex(d - 1)
    if k < .15: return '(%s%s)' % (R.choice(['-', '~', '!', '+']), a)
    if k < .3: return '((%s)%s)' % (R.choice(TY), a)
    b = ex(d - 1)
    if k < .4: return '(%s ? %s : %s)' % (a, b, ex(d - 1))
    if k < .5: return '(%s %s (%s & 15))' % (a, R.choice(['<<', '>>']), b)
    if k < .62: return '(%s %s ((%s & 1023) + 1))' % (a, R.choice('/%'), b)
    if k < .7: return '(%s %s= %s)' % (R.choice(V)[0], R.choice(['', '+', '-', '*', '&', '|', '^']), b)
    if k < .76: return '(%s)' % R.choice(['%s++', '--%s', '%s--', '++%s']) % R.choice(V)[0]
    if k < .8: return '((int)((%s) %% 1000 * 1.5 + (%s & 7) / 2.0f))' % (a, b)
    return '(%s %s %s)' % (a, R.choice('+ - * & | ^ < > <= >= == != && ||'.split()), b)
L = []
while len(L) < n:
    e = ex(4)
    c = sum(e.count(o) for o in (' = ', '+= ', '-= ', '*= ', '&= ', '|= ', '^= ', '++', '--'))
    if c == 0: L.append('r = (long)(%s);' % e)
    elif c == 1:     # 副作用つきの式は、単独の代入文にして順序の問題を避ける
        v, t = R.choice(V)
        a, b = R.choice(V)[0], ex(2)
        if any(o in b for o in ('= ', '++', '--')) and not any(o in b for o in ('==', '<=', '>=', '!=')): continue
        if any(o in b for o in ('++', '--', ' = ', '+= ', '-= ', '*= ', '&= ', '|= ', '^= ')): continue
        L.append('r = (long)(%s %s %s);' % (v, R.choice(['=', '+=', '-=', '*=', '&=', '|=', '^=']), b))
        L.append('r = (long)(%s%s);' % (a, R.choice(['++', '--'])))
decl = ' '.join('%s %s = (%s)%dL;' % (t, v, t, R.choice([-1, 1]) * R.randrange(1 << R.choice([4, 8, 31, 62]))) for v, t in V)
mem = ' '.join('p[%d] = &%s;' % (i, v) for i, (v, _) in enumerate(V)) if seed % 2 else ''
src = '#include <stdio.h>\nint main(void) { void *p[16]; (void)p; %s %s long r;\n%s\nreturn 0; }\n' % (decl, mem, '\n'.join('%s printf("%d %%ld\\n", r);' % (x, i) for i, x in enumerate(L)))
with tempfile.TemporaryDirectory() as d:
    c, x = d + '/a.c', d + '/a'
    open(c, 'w').write(src)
    subprocess.check_call(['gcc', '-w', '-fwrapv', '-fsigned-char', '-O0', '-o', x, c])
    w = subprocess.run([x], stdout=subprocess.PIPE).stdout.decode().split('\n')
    g = subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'pycc.py'), c], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    o = g.stdout.decode().split('\n')
    if 'エラー' in g.stderr.decode() or 'Traceback' in g.stderr.decode(): print(seed, g.stderr.decode()[-600:])
    for i, (p, q) in enumerate(zip(w, o)):
        if p != q:
            print('違い: seed', seed, L[i], 'gcc:', p, 'pycc:', q)
            sys.exit(1)
    sys.exit(len(w) != len(o))

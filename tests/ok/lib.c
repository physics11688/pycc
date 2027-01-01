#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <stdarg.h>
#include <assert.h>
int sumv(int n, ...) { va_list ap; va_start(ap, n); int s = 0; while (n--) s += va_arg(ap, int); va_end(ap); return s; }
void logf2(const char *fmt, ...) { va_list ap; va_start(ap, fmt); vprintf(fmt, ap); va_end(ap); }
int main(int argc, char *argv[]) {
    char b[64] = "abc"; strcat(b, "def"); strncat(b, "ghijk", 2); printf("%s %zu\n", b, strlen(b));
    printf("%d %d %d\n", strcmp("a", "b") < 0, strcmp("b", "a") > 0, strncmp("abx", "aby", 2));
    printf("%s %s %s\n", strchr(b, 'd'), strrchr("a/b/c", '/'), strstr(b, "ef")); printf("%d\n", strstr(b, "zz") == NULL);
    char t[] = "a,b;;c"; for (char *p = strtok(t, ",;"); p; p = strtok(NULL, ",;")) printf("[%s]", p); puts("");
    memset(b, 'x', 3); b[3] = 0; puts(b); memcpy(b, "12", 3); puts(b); printf("%d\n", memcmp("ab", "ac", 2) < 0);
    printf("%d %ld %.3f %ld %ld\n", atoi(" -42abc"), atol("99"), atof("3.5e2x"), strtol("ff", NULL, 16), strtol("0x1A", 0, 0));
    char *e; long v = strtol("12xyz", &e, 10); printf("%ld %s\n", v, e);
    printf("%d %d %d %c\n", !!isalpha('a'), !!isdigit('a'), !!isspace('\n'), toupper('q'));
    printf("%.4f %.4f %.4f %.1f %.1f %.1f\n", sqrt(2), pow(2, 0.5), sin(1), floor(-1.5), ceil(-1.5), round(2.5));
    printf("%.3f %.3f %.3f %d %f\n", fmod(7.5, 2), fabs(-2.0), log(M_E), abs(-5), sqrt(-1) != sqrt(-1) ? 1. : 0.);
    printf("%d\n", sumv(4, 1, 2, 3, 4)); logf2("%s %d %.1f\n", "log", 5, 2.5);
    char s[32]; int n = sprintf(s, "%03d-%s", 7, "x"); printf("%s %d\n", s, n); n = snprintf(s, 5, "abcdefgh"); printf("%s %d\n", s, n);
    int a, c; float f; double d; char w[10], ch; n = sscanf("12 34 5.5 6.25 word x", "%d%d%f%lf%9s %c", &a, &c, &f, &d, w, &ch); printf("%d %d %d %.2f %.2f %s %c\n", n, a, c, f, d, w, ch);
    n = sscanf("10/20", "%d/%d", &a, &c); printf("%d %d %d\n", n, a, c); n = sscanf("abc", "%d", &a); printf("%d\n", n); n = sscanf("k=v1", "%[^=]=%s", w, s); printf("%d %s %s\n", n, w, s);
    FILE *fp = fopen("/tmp/pycc_t.txt", "w"); if (!fp) return 1; for (int i = 0; i < 3; i++) fprintf(fp, "line %d\n", i); fclose(fp);
    fp = fopen("/tmp/pycc_t.txt", "r"); char line[80]; while (fgets(line, sizeof line, fp)) { line[strcspn(line, "\n")] = '\0'; printf("<%s>", line); } printf("%d\n", feof(fp) != 0);
    rewind(fp); int q; while ((q = fgetc(fp)) != EOF) if (q == '\n') putchar('|'); else putchar(q); puts(""); fseek(fp, 5, SEEK_SET); fscanf(fp, "%d", &a); printf("%d %ld\n", a, ftell(fp)); fclose(fp); remove("/tmp/pycc_t.txt");
    printf("%d\n", fopen("/no/such", "r") == NULL); assert(1 + 1 == 2);
    while (scanf("%d", &a) == 1) printf("got %d\n", a); scanf("%s", s); puts(s); getchar(); fgets(line, 80, stdin); printf("[%s]", line); printf("%d\n", getchar());
    printf("%5.1f%%\n日本語 %s\n", 12.34, "文字"); printf("%d\n", argc);
    return 0;
}

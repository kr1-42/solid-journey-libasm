#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>

extern size_t ft_strlen(const char *s);
extern char  *ft_strcpy(char *dst, const char *src);
extern int    ft_strcmp(const char *s1, const char *s2);
extern ssize_t ft_write(int fd, const void *buf, size_t count);
extern ssize_t ft_read(int fd, void *buf, size_t count);
extern char  *ft_strdup(const char *s);

static int g_pass = 0;
static int g_fail = 0;

#define CHECK(desc, cond) do { \
    if (cond) { g_pass++; } \
    else { g_fail++; printf("  [FAIL] %s\n", desc); } \
} while (0)

static void section(const char *name)
{
    printf("\n== %s ==\n", name);
}

static void test_strlen(void)
{
    section("ft_strlen");
    CHECK("empty string", ft_strlen("") == strlen(""));
    CHECK("simple word", ft_strlen("meow") == strlen("meow"));
    CHECK("with spaces", ft_strlen("hello world") == strlen("hello world"));
    CHECK("long string", ft_strlen("the quick brown fox jumps over the lazy dog") ==
                          strlen("the quick brown fox jumps over the lazy dog"));

    char buf[300];
    memset(buf, 'a', sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    CHECK("300-char string", ft_strlen(buf) == strlen(buf));
}

static void test_strcpy(void)
{
    section("ft_strcpy");
    char dst_ft[64], dst_libc[64];

    const char *cases[] = { "", "a", "meow", "hello world", "line\nwith\nnewlines" };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        memset(dst_ft, 0xAA, sizeof(dst_ft));
        memset(dst_libc, 0xAA, sizeof(dst_libc));
        char *ret_ft = ft_strcpy(dst_ft, cases[i]);
        char *ret_libc = strcpy(dst_libc, cases[i]);
        char desc[128];
        snprintf(desc, sizeof(desc), "copy \"%s\" content matches", cases[i]);
        CHECK(desc, memcmp(dst_ft, dst_libc, strlen(cases[i]) + 1) == 0);
        snprintf(desc, sizeof(desc), "copy \"%s\" return value == dst", cases[i]);
        CHECK(desc, ret_ft == dst_ft);
        (void)ret_libc;
    }
}

static void test_strcmp(void)
{
    section("ft_strcmp");
    struct { const char *a, *b; } cases[] = {
        {"", ""},
        {"meow", "meow"},
        {"meow", "meowing"},
        {"meowing", "meow"},
        {"abc", "abd"},
        {"abd", "abc"},
        {"Abc", "abc"},
        {"", "a"},
        {"a", ""},
    };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        int r_ft = ft_strcmp(cases[i].a, cases[i].b);
        int r_libc = strcmp(cases[i].a, cases[i].b);
        char desc[128];
        snprintf(desc, sizeof(desc), "cmp(\"%s\",\"%s\") sign matches (ft=%d libc=%d)",
                 cases[i].a, cases[i].b, r_ft, r_libc);
        int sign_matches = (r_ft == 0 && r_libc == 0) ||
                            (r_ft > 0 && r_libc > 0) ||
                            (r_ft < 0 && r_libc < 0);
        CHECK(desc, sign_matches);
    }
}

static void test_write(void)
{
    section("ft_write");

    char tmpl_ft[] = "/tmp/ft_write_XXXXXX";
    char tmpl_libc[] = "/tmp/ft_write_XXXXXX";
    int fd_ft = mkstemp(tmpl_ft);
    int fd_libc = mkstemp(tmpl_libc);
    CHECK("mkstemp succeeded", fd_ft >= 0 && fd_libc >= 0);

    const char *msg = "hello from ft_write\n";
    ssize_t r_ft = ft_write(fd_ft, msg, strlen(msg));
    ssize_t r_libc = write(fd_libc, msg, strlen(msg));
    CHECK("write return value matches byte count", r_ft == r_libc && r_ft == (ssize_t)strlen(msg));

    close(fd_ft);
    close(fd_libc);

    char buf_ft[64] = {0}, buf_libc[64] = {0};
    int rfd_ft = open(tmpl_ft, O_RDONLY);
    int rfd_libc = open(tmpl_libc, O_RDONLY);
    read(rfd_ft, buf_ft, sizeof(buf_ft));
    read(rfd_libc, buf_libc, sizeof(buf_libc));
    close(rfd_ft);
    close(rfd_libc);
    CHECK("file content matches libc write", memcmp(buf_ft, buf_libc, strlen(msg)) == 0);

    unlink(tmpl_ft);
    unlink(tmpl_libc);

    errno = 0;
    ssize_t r_ft_bad = ft_write(-1, msg, strlen(msg));
    int errno_ft = errno;
    errno = 0;
    ssize_t r_libc_bad = write(-1, msg, strlen(msg));
    int errno_libc = errno;
    CHECK("bad fd returns -1", r_ft_bad == -1 && r_libc_bad == -1);
    CHECK("bad fd sets same errno (EBADF)", errno_ft == errno_libc);
}

static void test_read(void)
{
    section("ft_read");

    char tmpl[] = "/tmp/ft_read_XXXXXX";
    int fd = mkstemp(tmpl);
    const char *content = "some content to read back\n";
    write(fd, content, strlen(content));
    close(fd);

    char buf_ft[64] = {0}, buf_libc[64] = {0};
    int fd_ft = open(tmpl, O_RDONLY);
    int fd_libc = open(tmpl, O_RDONLY);
    ssize_t r_ft = ft_read(fd_ft, buf_ft, sizeof(buf_ft));
    ssize_t r_libc = read(fd_libc, buf_libc, sizeof(buf_libc));
    close(fd_ft);
    close(fd_libc);
    unlink(tmpl);

    CHECK("read return value matches", r_ft == r_libc && r_ft == (ssize_t)strlen(content));
    CHECK("read content matches", memcmp(buf_ft, buf_libc, r_libc) == 0);

    errno = 0;
    ssize_t r_ft_bad = ft_read(-1, buf_ft, sizeof(buf_ft));
    int errno_ft = errno;
    errno = 0;
    ssize_t r_libc_bad = read(-1, buf_libc, sizeof(buf_libc));
    int errno_libc = errno;
    CHECK("bad fd returns -1", r_ft_bad == -1 && r_libc_bad == -1);
    CHECK("bad fd sets same errno (EBADF)", errno_ft == errno_libc);
}

static void test_strdup(void)
{
    section("ft_strdup");
    printf("[debug] running ft_strdup tests\n");

    const char *cases[] = { "", "meow", "a slightly longer string here" };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        char src[64];
        strcpy(src, cases[i]);
        char *dup = ft_strdup(src);
        char desc[128];
        snprintf(desc, sizeof(desc), "strdup(\"%s\") non-null", cases[i]);
        CHECK(desc, dup != NULL);
        if (dup) {
            snprintf(desc, sizeof(desc), "strdup(\"%s\") content matches", cases[i]);
            CHECK(desc, strcmp(dup, cases[i]) == 0);
            snprintf(desc, sizeof(desc), "strdup(\"%s\") returns new pointer", cases[i]);
            CHECK(desc, dup != src);

            /* mutate the source; dup must be unaffected (real copy, not aliasing) */
            if (src[0]) src[0] = 'Z';
            snprintf(desc, sizeof(desc), "strdup(\"%s\") independent of source", cases[i]);
            CHECK(desc, strcmp(dup, cases[i]) == 0);

            free(dup);
        }
    }
}

int main(void)
{
    test_strlen();
    test_strcpy();
    test_strcmp();
    test_write();
    test_read();
    test_strdup();

    printf("\n==================\n");
    printf("Passed: %d  Failed: %d\n", g_pass, g_fail);
    printf("==================\n");
    return g_fail != 0;
}

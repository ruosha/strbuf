#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include <ctype.h>
struct strbuf
{
    int len;   // 当前缓冲区（字符串）长度
    int alloc; // 当前缓冲区（字符串）容量
    char *buf; // 缓冲区（字符串）
};
// 初始化 sb 结构体，容量为 alloc
void strbuf_init(struct strbuf *sb, size_t alloc);
// 将字符串填充到 sb 中，长度为 len，容量为 alloc
void strbuf_attach(struct strbuf *sb, void *str, size_t len, size_t alloc);
// 释放 sb 结构体的内存
void strbuf_release(struct strbuf *sb);
// 交换两个 strbuf
void strbuf_swap(struct strbuf *a, struct strbuf *b);
// 将 sb 中的原始内存取出，并将 sz 设置为其 alloc 大小
char *strbuf_detach(struct strbuf *sb, size_t *sz);
// 比较两个 strbuf 的内存是否相同
int strbuf_cmp(const struct strbuf *first, const struct strbuf *second);
// 清空 sb
void strbuf_reset(struct strbuf *sb);
// 确保在 len 之后 strbuf 中至少有 extra 个字节的空闲空间可用
void strbuf_grow(struct strbuf *sb, size_t extra);
// 向 sb 追加长度为 len 的数据 data
void strbuf_add(struct strbuf *sb, const void *data, size_t len);
// 向 sb 追加一个字符 c
void strbuf_addch(struct strbuf *sb, int c);
// 向 sb 追加一个字符串 s
void strbuf_addstr(struct strbuf *sb, const char *s);
// 向一个 sb 追加另一个 strbuf 的数据
void strbuf_addbuf(struct strbuf *sb, const struct strbuf *sb2);
// 设置 sb 的长度 len
void strbuf_setlen(struct strbuf *sb, size_t len);
// 计算 sb 目前仍可以向后追加的字符串长度
size_t strbuf_avail(const struct strbuf *sb);
// 向 sb 内存坐标为 pos 位置插入长度为 len 的数据 data
void strbuf_insert(struct strbuf *sb, size_t pos, const void *data, size_t len);
// 去除 sb 缓冲区左端的所有空格、制表符和'\t'字符
void strbuf_ltrim(struct strbuf *sb);
// 去除 sb 缓冲区右端的所有空格、制表符和'\t'字符
void strbuf_rtrim(struct strbuf *sb);
// 删除 sb 缓冲区从 pos 坐标开始长度为 len 的内容
void strbuf_remove(struct strbuf *sb, size_t pos, size_t len);
static int test_passed = 0;
static int test_failed = 0;

static void check(int ok, const char *name)
{
    if (ok)
    {
        test_passed++;
        printf("[PASS] %s\n", name);
    }
    else
    {
        test_failed++;
        printf("[FAIL] %s\n", name);
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); // 源码为 UTF-8，控制台默认 GBK 会乱码
#endif
    // 虽然这个缩写是碰巧但还是很难绷得住
    // 以下 main 函数测试部分由 ai 生成
    struct strbuf sb, sb2, a, b;
    char *p;
    size_t sz;

    /* init / release */
    strbuf_init(&sb, 16);
    check(sb.buf != NULL, "init: buf 分配成功");
    check(sb.len == 0, "init: len == 0");
    check(sb.alloc == 16, "init: alloc == 16");
    check(sb.buf[0] == '\0', "init: buf[0] == '\\0'");
    check(strbuf_avail(&sb) == 15, "init: avail == 15");
    strbuf_release(&sb);
    check(sb.buf == NULL && sb.len == 0 && sb.alloc == 0, "release: 字段清零");
    check(strbuf_avail(&sb) == 0, "release: avail == 0");

    /* attach */
    strbuf_attach(&sb, "xiyou", 5, 10);
    check(sb.len == 5 && sb.alloc == 10, "attach: len == 5 && alloc == 10");
    check(strcmp(sb.buf, "xiyou") == 0, "attach: buf == \"xiyou\"");
    check(strbuf_avail(&sb) == 4, "attach: avail == 4");

    /* addstr 触发扩容 */
    strbuf_addstr(&sb, "linux");
    check(sb.len == 10 && sb.alloc >= 11, "addstr: 追加后自动扩容");
    check(strcmp(sb.buf, "xiyoulinux") == 0, "addstr: buf == \"xiyoulinux\"");
    check(strbuf_avail(&sb) == (size_t)(sb.alloc - sb.len - 1), "addstr: avail 计算正确");

    /* addch */
    strbuf_addch(&sb, '!');
    check(sb.len == 11, "addch: len == 11");
    check(strcmp(sb.buf, "xiyoulinux!") == 0, "addch: buf == \"xiyoulinux!\"");

    /* add */
    strbuf_add(&sb, "AB", 2);
    check(sb.len == 13, "add: len == 13");
    check(strcmp(sb.buf, "xiyoulinux!AB") == 0, "add: buf == \"xiyoulinux!AB\"");

    /* addbuf */
    strbuf_init(&sb2, 4);
    strbuf_add(&sb2, "ok", 2);
    strbuf_addbuf(&sb2, &sb);
    check(sb2.len == 15, "addbuf: len == 15");
    check(strcmp(sb2.buf, "okxiyoulinux!AB") == 0, "addbuf: buf == \"okxiyoulinux!AB\"");
    strbuf_release(&sb2);
    strbuf_release(&sb);

    /* addbuf 拷贝二进制数据（含 '\0'） */
    strbuf_attach(&a, "a\0b", 3, 4);
    strbuf_init(&b, 4);
    strbuf_addbuf(&b, &a);
    check(b.len == 3, "addbuf 二进制: len == 3");
    check(memcmp(b.buf, "a\0b", 3) == 0, "addbuf 二进制: 内容完整（含 '\\0'）");
    strbuf_release(&a);
    strbuf_release(&b);

    /* addbuf 自追加 */
    strbuf_init(&b, 4);
    strbuf_addstr(&b, "abc");
    strbuf_addbuf(&b, &b);
    check(b.len == 6, "addbuf 自追加: len == 6");
    check(strcmp(b.buf, "abcabc") == 0, "addbuf 自追加: buf == \"abcabc\"");
    strbuf_release(&b);

    /* cmp */
    strbuf_attach(&a, "abc", 3, 4);
    strbuf_attach(&b, "abc", 3, 4);
    check(strbuf_cmp(&a, &b) == 0, "cmp: 相同内容返回 0");
    strbuf_addch(&b, 'd');
    check(strbuf_cmp(&a, &b) < 0, "cmp: 长度不同时结果 < 0");
    strbuf_setlen(&b, 3);
    b.buf[0] = 'x';
    check(strbuf_cmp(&a, &b) != 0, "cmp: 长度相同内容不同返回非 0");

    /* swap */
    strbuf_swap(&a, &b);
    check(strcmp(a.buf, "xbc") == 0 && a.len == 3, "swap: a 变成 \"xbc\"");
    check(strcmp(b.buf, "abc") == 0 && b.len == 3, "swap: b 变成 \"abc\"");
    strbuf_release(&a);
    strbuf_release(&b);

    /* reset */
    strbuf_attach(&a, "hello", 5, 10);
    strbuf_reset(&a);
    check(a.len == 0 && a.alloc == 10, "reset: len 清零，alloc 不变");
    check(a.buf[0] == '\0', "reset: buf[0] == '\\0'");

    /* grow */
    strbuf_release(&a);
    strbuf_init(&a, 4);
    strbuf_grow(&a, 0);
    check(a.alloc == 4, "grow: extra == 0 不扩容");
    strbuf_grow(&a, 10);
    check(a.alloc >= 11, "grow: 扩容后 alloc >= 11");
    check(strbuf_avail(&a) >= 10, "grow: 扩容后 avail >= 10");
    strbuf_release(&a);

    /* detach */
    strbuf_attach(&a, "detach", 6, 10);
    p = strbuf_detach(&a, &sz);
    check(p != NULL, "detach: 返回非空指针");
    check(sz == 10, "detach: *sz == alloc == 10");
    check(strcmp(p, "detach") == 0, "detach: 内容为 \"detach\"");
    check(a.buf == NULL && a.len == 0 && a.alloc == 0, "detach: sb 被清空");
    free(p);

    /* setlen */
    strbuf_attach(&a, "abcdef", 6, 10);
    strbuf_setlen(&a, 3);
    check(a.len == 3 && strcmp(a.buf, "abc") == 0, "setlen: 截断为 \"abc\"");
    strbuf_setlen(&a, 100); // 超过容量被钳制到 alloc - 1
    check(a.len == 9 && a.buf[9] == '\0', "setlen: 超容量钳制到 alloc - 1");
    strbuf_release(&a);

    /* insert */
    strbuf_attach(&a, "helloworld", 10, 11);
    strbuf_insert(&a, 5, ", ", 2);
    check(a.len == 12 && strcmp(a.buf, "hello, world") == 0, "insert: 中间插入 \", \"");
    strbuf_insert(&a, 0, ">>", 2);
    check(a.len == 14 && strcmp(a.buf, ">>hello, world") == 0, "insert: 头部插入 \">>\"");
    strbuf_insert(&a, 100, "!", 1); // pos 越界按末尾处理
    check(a.len == 15 && strcmp(a.buf, ">>hello, world!") == 0, "insert: pos 越界按末尾处理");
    strbuf_insert(&a, 2, a.buf, 2); // 自引用插入
    check(a.len == 17 && strcmp(a.buf, ">>>>hello, world!") == 0, "insert: 自引用插入");
    strbuf_release(&a);

    /* ltrim */
    strbuf_attach(&a, "   \t\nabc  ", 10, 11);
    strbuf_ltrim(&a);
    check(a.len == 5 && strcmp(a.buf, "abc  ") == 0, "ltrim: 去掉前导空白");
    strbuf_release(&a);
    strbuf_attach(&a, "   \t", 4, 5); // 全空白
    strbuf_ltrim(&a);
    check(a.len == 0 && a.buf[0] == '\0', "ltrim: 全空白变空串");
    strbuf_release(&a);
    strbuf_attach(&a, "abc", 3, 4); // 无前导空白
    strbuf_ltrim(&a);
    check(a.len == 3 && strcmp(a.buf, "abc") == 0, "ltrim: 无前导空白保持不变");
    strbuf_release(&a);

    /* rtrim */
    strbuf_attach(&a, "  abc \t\n", 8, 9);
    strbuf_rtrim(&a);
    check(a.len == 5 && strcmp(a.buf, "  abc") == 0, "rtrim: 去掉尾部空白");
    strbuf_release(&a);
    strbuf_attach(&a, " \t \n", 4, 5); // 全空白
    strbuf_rtrim(&a);
    check(a.len == 0 && a.buf[0] == '\0', "rtrim: 全空白变空串");
    strbuf_release(&a);
    strbuf_attach(&a, "abc", 3, 4); // 无尾部空白
    strbuf_rtrim(&a);
    check(a.len == 3 && strcmp(a.buf, "abc") == 0, "rtrim: 无尾部空白保持不变");
    strbuf_release(&a);

    /* remove */
    strbuf_attach(&a, "abcdef", 6, 7);
    strbuf_remove(&a, 1, 2);
    check(a.len == 4 && strcmp(a.buf, "adef") == 0, "remove: 删除中间 (1,2) -> \"adef\"");
    strbuf_remove(&a, 0, 4); // 删光
    check(a.len == 0 && a.buf[0] == '\0', "remove: 删光后为空串");
    strbuf_release(&a);
    strbuf_attach(&a, "abcdef", 6, 7);
    strbuf_remove(&a, 4, 100); // len 越界，按剩余长度截断
    check(a.len == 4 && strcmp(a.buf, "abcd") == 0, "remove: len 越界按剩余长度截断");
    strbuf_remove(&a, 100, 2); // pos 越界，无操作
    check(a.len == 4 && strcmp(a.buf, "abcd") == 0, "remove: pos 越界无操作");
    strbuf_remove(&a, 2, 0); // len 为 0，无操作
    check(a.len == 4 && strcmp(a.buf, "abcd") == 0, "remove: len 为 0 无操作");
    strbuf_release(&a);

    printf("\n%d passed, %d failed\n", test_passed, test_failed);
    if (test_failed > 0)
        return 1;
    puts("all tests passed");
    return 0;
}
void strbuf_init(struct strbuf *sb, size_t alloc)
{
    sb->buf = (char *)malloc(alloc);
    sb->len = 0;
    sb->alloc = (int)alloc;
    if (sb->buf)
        sb->buf[0] = '\0';
}
void strbuf_attach(struct strbuf *sb, void *str, size_t len, size_t alloc)
{
    sb->buf = (char *)malloc(alloc);
    if (!sb->buf)
    {
        sb->len = 0;
        sb->alloc = 0;
        return;
    }
    if (len > 0)
        memcpy(sb->buf, str, len);
    if (len < alloc)
        sb->buf[len] = '\0';
    sb->len = (int)len;
    sb->alloc = (int)alloc;
}
void strbuf_release(struct strbuf *sb)
{
    free(sb->buf);
    sb->buf = NULL;
    sb->len = 0;
    sb->alloc = 0;
}
void strbuf_swap(struct strbuf *a, struct strbuf *b)
{
    struct strbuf t = *a;
    *a = *b;
    *b = t;
}
char *strbuf_detach(struct strbuf *sb, size_t *sz)
{
    char *p = sb->buf;
    if (sz)
        *sz = (size_t)sb->alloc;
    sb->buf = NULL;
    sb->len = 0;
    sb->alloc = 0;
    return p;
}
int strbuf_cmp(const struct strbuf *first, const struct strbuf *second)
{
    if (first->len != second->len)
        return first->len - second->len;
    return memcmp(first->buf, second->buf, (size_t)first->len);
}
void strbuf_reset(struct strbuf *sb)
{
    if (sb->buf)
        sb->buf[0] = '\0';
    sb->len = 0;
}
void strbuf_grow(struct strbuf *sb, size_t extra)
{
    size_t need;
    size_t new_alloc;
    char *n;
    if (strbuf_avail(sb) >= extra) // 不需要扩容,直接返回
        return;
    need = (size_t)sb->len + extra + 1;
    new_alloc = sb->alloc > 0 ? (size_t)sb->alloc : 16; // 未分配过时从 16 开始
    while (new_alloc < need)
        new_alloc *= 2;                      // 每次扩大二倍直到满足需求
    n = (char *)realloc(sb->buf, new_alloc); // 重新分配内存
    if (!n)
        return;
    sb->buf = n;
    sb->alloc = (int)new_alloc;
}
// 这几个 add 都大差不差,先判断缓冲区是否够用,不够就先扩容
// 由于填充时替换了原来的 0,故结尾统一补 0
void strbuf_add(struct strbuf *sb, const void *data, size_t len)
{
    if (strbuf_avail(sb) < len)
        strbuf_grow(sb, len);
    memcpy(sb->buf + sb->len, data, len);
    sb->len += (int)len;
    sb->buf[sb->len] = '\0';
}
void strbuf_addch(struct strbuf *sb, int c)
{
    if (strbuf_avail(sb) < 1)
        strbuf_grow(sb, 1);
    sb->buf[sb->len] = (char)c;
    sb->len++;
    sb->buf[sb->len] = '\0';
}
void strbuf_addstr(struct strbuf *sb, const char *s)
{
    size_t l = strlen(s);
    if (strbuf_avail(sb) < l)
        strbuf_grow(sb, l);
    memcpy(sb->buf + sb->len, s, l);
    sb->len += (int)l;
    sb->buf[sb->len] = '\0';
}
void strbuf_addbuf(struct strbuf *sb, const struct strbuf *sb2)
{
    size_t len = (size_t)sb2->len;
    if (sb == sb2)
    {
        strbuf_grow(sb, len);
        memmove(sb->buf + sb->len, sb->buf, len);
        sb->len += (int)len;
        sb->buf[sb->len] = '\0';
        return;
    }
    strbuf_add(sb, sb2->buf, len);
}
void strbuf_setlen(struct strbuf *sb, size_t len)
{
    size_t max = (sb->alloc > 0) ? (size_t)sb->alloc - 1 : 0;
    if (len > max)
        len = max;
    sb->len = (int)len;
    if (sb->buf)
        sb->buf[len] = '\0';
}
size_t strbuf_avail(const struct strbuf *sb)
{
    // 避免输出负数(虽然实际上是大整数)
    return (sb->alloc > sb->len) ? (size_t)(sb->alloc - sb->len - 1) : 0;
}
void strbuf_insert(struct strbuf *sb, size_t pos, const void *data, size_t len)
{
    char *tmp = NULL;
    const void *src = data;
    size_t lo = (size_t)sb->buf, hi = lo + (size_t)sb->alloc;
    // data 指向 sb->buf 自身时,扩容的 realloc 会使原指针失效,且 memmove 会改动源数据,先拷贝一份
    if (sb->buf && (size_t)data >= lo && (size_t)data < hi)
    {
        tmp = (char *)malloc(len);
        if (!tmp)
            return;
        memcpy(tmp, data, len);
        src = tmp;
    }
    // pos 越界按末尾处理
    if (pos > (size_t)sb->len)
        pos = (size_t)sb->len;
    strbuf_grow(sb, len);
    // 先把 pos 之后的数据后移 len 字节腾出空间
    memmove(sb->buf + pos + len, sb->buf + pos, (size_t)sb->len - pos);
    memcpy(sb->buf + pos, src, len);
    sb->len += (int)len;
    sb->buf[sb->len] = '\0';
    free(tmp);
}
void strbuf_ltrim(struct strbuf *sb)
{
    int k = 0;
    while (k < sb->len && isspace((unsigned char)sb->buf[k]))
        k++;
    if (k > 0)
    {
        memmove(sb->buf, sb->buf + k, (size_t)(sb->len - k));
        sb->len -= k;
        sb->buf[sb->len] = '\0';
    }
}
void strbuf_rtrim(struct strbuf *sb)
{
    int k = sb->len;
    while (k > 0 && isspace((unsigned char)sb->buf[k - 1]))
        k--;
    sb->len = k;
    sb->buf[k] = '\0';
}
void strbuf_remove(struct strbuf *sb, size_t pos, size_t len)
{
    // 防止越界
    if (pos > (size_t)sb->len)
        pos = (size_t)sb->len;
    if (len > (size_t)sb->len - pos)
        len = (size_t)sb->len - pos;
    if (len == 0) // 无需删除
        return;
    memmove(sb->buf + pos, sb->buf + pos + len, (size_t)sb->len - pos - len);
    sb->len -= (int)len;
    sb->buf[sb->len] = '\0';
}
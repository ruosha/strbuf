#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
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
int main()
{
    // 虽然这个缩写是碰巧但还是很难绷得住
    // 以下 main 函数测试部分由 ai 生成
    struct strbuf sb, sb2, a, b;
    char *p;
    size_t sz;

    /* init / release */
    strbuf_init(&sb, 16);
    assert(sb.buf != NULL);
    assert(sb.len == 0);
    assert(sb.alloc == 16);
    assert(sb.buf[0] == '\0');
    assert(strbuf_avail(&sb) == 15);
    strbuf_release(&sb);
    assert(sb.buf == NULL && sb.len == 0 && sb.alloc == 0);
    assert(strbuf_avail(&sb) == 0);

    /* attach */
    strbuf_attach(&sb, "xiyou", 5, 10);
    assert(sb.len == 5 && sb.alloc == 10);
    assert(strcmp(sb.buf, "xiyou") == 0);
    assert(strbuf_avail(&sb) == 4);

    /* addstr 触发扩容 */
    strbuf_addstr(&sb, "linux");
    assert(sb.len == 10 && sb.alloc >= 11);
    assert(strcmp(sb.buf, "xiyoulinux") == 0);
    assert(strbuf_avail(&sb) == (size_t)(sb.alloc - sb.len - 1));

    /* addch */
    strbuf_addch(&sb, '!');
    assert(sb.len == 11);
    assert(strcmp(sb.buf, "xiyoulinux!") == 0);

    /* add */
    strbuf_add(&sb, "AB", 2);
    assert(sb.len == 13);
    assert(strcmp(sb.buf, "xiyoulinux!AB") == 0);

    /* addbuf */
    strbuf_init(&sb2, 4);
    strbuf_add(&sb2, "ok", 2);
    strbuf_addbuf(&sb2, &sb);
    assert(sb2.len == 15);
    assert(strcmp(sb2.buf, "okxiyoulinux!AB") == 0);
    strbuf_release(&sb2);
    strbuf_release(&sb);

    /* addbuf 拷贝二进制数据（含 '\0'） */
    strbuf_attach(&a, "a\0b", 3, 4);
    strbuf_init(&b, 4);
    strbuf_addbuf(&b, &a);
    assert(b.len == 3);
    assert(memcmp(b.buf, "a\0b", 3) == 0);
    strbuf_release(&a);
    strbuf_release(&b);

    /* addbuf 自追加 */
    strbuf_init(&b, 4);
    strbuf_addstr(&b, "abc");
    strbuf_addbuf(&b, &b);
    assert(b.len == 6);
    assert(strcmp(b.buf, "abcabc") == 0);
    strbuf_release(&b);

    /* cmp */
    strbuf_attach(&a, "abc", 3, 4);
    strbuf_attach(&b, "abc", 3, 4);
    assert(strbuf_cmp(&a, &b) == 0);
    strbuf_addch(&b, 'd');
    assert(strbuf_cmp(&a, &b) < 0);
    strbuf_setlen(&b, 3);
    b.buf[0] = 'x';
    assert(strbuf_cmp(&a, &b) != 0);

    /* swap */
    strbuf_swap(&a, &b);
    assert(strcmp(a.buf, "xbc") == 0 && a.len == 3);
    assert(strcmp(b.buf, "abc") == 0 && b.len == 3);
    strbuf_release(&a);
    strbuf_release(&b);

    /* reset */
    strbuf_attach(&a, "hello", 5, 10);
    strbuf_reset(&a);
    assert(a.len == 0 && a.alloc == 10);
    assert(a.buf[0] == '\0');

    /* grow */
    strbuf_release(&a);
    strbuf_init(&a, 4);
    strbuf_grow(&a, 0);
    assert(a.alloc == 4);
    strbuf_grow(&a, 10);
    assert(a.alloc >= 11);
    assert(strbuf_avail(&a) >= 10);
    strbuf_release(&a);

    /* detach */
    strbuf_attach(&a, "detach", 6, 10);
    p = strbuf_detach(&a, &sz);
    assert(p != NULL);
    assert(sz == 10);
    assert(strcmp(p, "detach") == 0);
    assert(a.buf == NULL && a.len == 0 && a.alloc == 0);
    free(p);

    /* setlen */
    strbuf_attach(&a, "abcdef", 6, 10);
    strbuf_setlen(&a, 3);
    assert(a.len == 3 && strcmp(a.buf, "abc") == 0);
    strbuf_setlen(&a, 100); // 超过容量被钳制到 alloc - 1
    assert(a.len == 9 && a.buf[9] == '\0');
    strbuf_release(&a);

    /* insert */
    strbuf_attach(&a, "helloworld", 10, 11);
    strbuf_insert(&a, 5, ", ", 2);
    assert(a.len == 12 && strcmp(a.buf, "hello, world") == 0);
    strbuf_insert(&a, 0, ">>", 2);
    assert(a.len == 14 && strcmp(a.buf, ">>hello, world") == 0);
    strbuf_insert(&a, 100, "!", 1); // pos 越界按末尾处理
    assert(a.len == 15 && strcmp(a.buf, ">>hello, world!") == 0);
    strbuf_insert(&a, 2, a.buf, 2); // 自引用插入
    assert(a.len == 17 && strcmp(a.buf, ">>>>hello, world!") == 0);
    strbuf_release(&a);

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
        new_alloc *= 2; // 每次扩大二倍直到满足需求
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
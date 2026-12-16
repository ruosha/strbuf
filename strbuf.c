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
void strbuf_init(struct strbuf *sb, size_t alloc)
{
    sb->buf = (char *)malloc(alloc);
    sb->len = 0;
    sb->alloc = (int)alloc;
    if (sb->buf)
        sb->buf[0] = '\0';
}
// 将字符串填充到 sb 中，长度为 len，容量为 alloc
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
    sb->len = (int)len;     // 有效长度
    sb->alloc = (int)alloc; // 容量
}
// 释放 sb 结构体的内存
void strbuf_release(struct strbuf *sb)
{
    free(sb->buf);
    sb->buf = NULL;
    sb->len = 0;
    sb->alloc = 0;
}
// 交换两个 strbuf
void strbuf_swap(struct strbuf *a, struct strbuf *b)
{
    struct strbuf t = *a;
    *a = *b;
    *b = t;
}
// 将 sb 中的原始内存取出，并将 sz 设置为其 alloc 大小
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
// 比较两个 strbuf 的内存是否相同
int strbuf_cmp(const struct strbuf *first, const struct strbuf *second)
{
    if (first->len != second->len)
        return first->len - second->len;
    return memcmp(first->buf, second->buf, (size_t)first->len);
}
// 清空 sb
void strbuf_reset(struct strbuf *sb)
{
    if (sb->buf)
        sb->buf[0] = '\0';
    sb->len = 0;
}
int main()
{
    struct strbuf sb;
    strbuf_init(&sb, 10);
    strbuf_attach(&sb, "xiyou", 5, 10);
    assert(strcmp(sb.buf, "xiyou") == 0);
    assert(strcmp(sb.buf, "xiyou") == 0);
    strbuf_release(&sb);
    return 0;
}
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>

#ifndef BUF_SIZE
#define BUF_SIZE 10
#endif

size_t ft_strlen(char *str)
{
    size_t i = 0;
    if (!str)
        return (0);
    while(str[i])
    {
        i++;
    }

    return (i);
}

static char *ft_strchr(char *str, int c)
{
    if (!str)
        return NULL;
    while(*str)
    {
        if (*str == (char)c)
            return str;
        str++;
    }
    if (c == '\0')
        return str;
    
    return NULL;
}

char *join_and_free(char *buf, char *tmp)
{

    size_t b_len = ft_strlen(buf);
    size_t t_len = ft_strlen(tmp);
    size_t i = 0, j = 0;

    char *res = malloc(b_len + t_len + 1);
    while(i < b_len)
    {
        res[i] = buf[i];
        i++;
    }
    while(j < t_len)
    {
        res[i + j] = tmp[j];
        j++;
    }
    res[i + j] = '\0';
    free(buf);
    return (res);
}

char *cut_line(char *buf)
{
    char *line;
    size_t i = 0, j = 0;

    if (!buf || !*buf)
        return NULL;
    while(buf[i] != '\n' && buf[i])
        i++;
    line = malloc(i + 1);
    while(j < i)
    {
        line[j] = buf[j];
        j++;
    }
    line[j] = '\0';

    return(line);
}

char *cut_buf(char *buf)
{
    size_t i = ft_strlen(buf);
    size_t j = 0;
    size_t k = 0;


    while(buf[j] != '\n' && buf[j])
        j++;
    if (!buf[j])
    {
        free(buf);
        return NULL;
    }
    j++;
    char *ret = malloc(i - j + 1);
    while(buf[j])
    {
        ret[k] = buf[j];
        k++;
        j++;
    }
    ret[k] = '\0';
    free(buf);
    return (ret);
}

char *get_next_line(int fd)
{
    static char *buf;
    char tmp[BUF_SIZE + 1];
    char *line;
    ssize_t bytes = 0;
    while(!buf || !ft_strchr(buf, '\n'))
    {
        bytes = read(fd , tmp, BUF_SIZE);
        if (bytes <= 0)
            break;
        tmp[bytes] = '\0';
        buf = join_and_free(buf, tmp);
        if(!buf || !*buf)
        {
            free(buf);
            buf = NULL;
            return NULL;
        }
    }
    line = cut_line(buf);
    buf = cut_buf(buf);

    return (line);
}

// int main()
// {
//     int fd = open("file.txt", O_RDONLY);

//     char *line;
//     while((line = get_next_line(fd)))
//     {
//         printf("%s", line);
//         free(line);
//     }

//     close(fd);
//     return (0);
// }
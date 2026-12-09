#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#define PATH_MAX_LEN 4096
static struct ls_opts
{
    int all;
    int recursion;
    int long_fmt;
} ls_opts;
typedef void (*opt_handler)(void);
static void show_all(void)
{
    ls_opts.all = 1;
}
static void recursion(void)
{
    ls_opts.recursion = 1;
}
static void show_long(void)
{
    ls_opts.long_fmt = 1;
}
struct opt
{
    char key;
    opt_handler handler;
};
static const struct opt opts[] = {
    {'a', show_all},
    {'R', recursion},
    {'l', show_long},
};
static void open_dir(const char *path);
static void open_dir(const char *path)
{
    DIR *dir = opendir(path);
    if (dir == NULL)
    {
        perror(path);
        return;
    }
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL)
    {
        const char *name = entry->d_name;
        if (!ls_opts.all && name[0] == '.')
            continue;
        char full[PATH_MAX_LEN];
        snprintf(full, sizeof full, "%s/%s", path, name);
        struct stat st;
        int have_stat = 0;
        if (ls_opts.long_fmt || ls_opts.recursion)
            have_stat = (stat(full, &st) == 0);
        if (ls_opts.long_fmt && have_stat)
            printf("%c %10lld  %s\n", S_ISDIR(st.st_mode) ? 'd' : '-',
                   (long long)st.st_size, name);
        else
            printf("%s\n", name);
        if (!ls_opts.recursion || !have_stat || !S_ISDIR(st.st_mode))
            continue;
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
            continue;
        printf("\n%s:\n", full);
        open_dir(full);
    }
    closedir(dir);
}
int main(int argc, char *argv[])
{
    for (int i = 1; i < argc; i++)
    {
        if (argv[i][0] != '-')
            continue;
        for (const char *p = argv[i] + 1; *p != '\0'; p++)
        {
            int matched = 0;
            for (size_t k = 0; k < sizeof opts / sizeof opts[0]; k++)
            {
                if (opts[k].key == *p)
                {
                    opts[k].handler();
                    matched = 1;
                    break;
                }
            }
            if (!matched)
            {
                fprintf(stderr, "ls: invalid option -- '%c'\n", *p);
                return 1;
            }
        }
    }
    int listed = 0;
    for (int i = 1; i < argc; i++)
    {
        if (argv[i][0] == '-')
            continue;
        open_dir(argv[i]);
        listed = 1;
    }
    if (!listed)
        open_dir(".");
    return 0;
}

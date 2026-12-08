#include <stdio.h>
#include <dirent.h>
int main(void)
{
    DIR *dir = opendir(".");
    if (dir == NULL)
    {
        perror("opendir");
        return 1;
    }
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL)
    {
        if (entry->d_name[0] == '.' &&
            (entry->d_name[1] == '\0' ||
             (entry->d_name[1] == '.' && entry->d_name[2] == '\0')))
            continue;
        printf("%s\n", entry->d_name);
    }
    closedir(dir);
    return 0;
}
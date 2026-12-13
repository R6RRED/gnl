#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include "get_next_line.h"

int check_string(char *str)
{
    int i = 1;
    if(str == NULL)
        return -1;
    while(str[i])
    {
        if(str[i] == '\n')
        return  0;
        i++;
    }
    return i;
}
t_size *write_in_node(t_size *node, char *str)
{
    int i = 0;
    if(node == NULL || str == NULL)
    return NULL;
    while(str[i])
    {
        node->value[i] = str[i];
        i++;
    }
    node->value[i] = '\0';
    return node;
} 
t_size *create_liste()
{
    t_size *liste = malloc (sizeof(t_size));
    if(liste == NULL)
    return NULL;

    liste->next = NULL;
    return liste;
}
t_size *addnode(char *str, t_size *list)
{
    int i =0;
    t_size *p;

     t_size *nn = malloc (sizeof(t_size));
     
     if(nn == NULL)
     return NULL;
     
     if(str == NULL || list == NULL)
     return NULL;

     while(str[i])
     {
        nn ->value[i]=str[i];
        i++;
     }
     nn ->value[i]= '\0';
     list = p;
     while((p->next) != NULL)
     {
        *p = *(p ->next);
     }
     list->next = nn;
     return liste;

}


char *get_next_line(int fd)
{
    char buf[10000];
    
    read(fd,buf,BUFF);
    if(check_string(buf) == 1)
    {

    }
    else
    {
        static t_size *list;
        list  = create_liste();

        list = write_in_node(list,buf);
        while(check_string(buf) > 0)
        {
            read(fd,buf,BUFF);
            addnode(buf,list);

        }
    }
}

int main()
{

    int fd;
    char buf[10000];
    int cr = 0;

    fd = open("file.txt",O_RDONLY);

    // t_size *str = read(fd,str,3);
    while((cr = read(fd,buf,BUFF)))
    {
        buf[cr] = '\0'; 
        printf("%s\n",buf);
    }

}


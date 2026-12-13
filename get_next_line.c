#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include "get_next_line.h"

int check_string(char *str)
{
    int i = 0;
    if(str == NULL)
        return -1;
    while(str[i])
    {
        if(str[i] == '\n')
        return  i;
        i++;
    }
    return -2;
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
     p = list;
     while((p->next) != NULL)
     {
        p = p ->next;
     }
     p ->next = nn;
     return list;

}


char *get_next_line(int fd)
{
    char buf[10000];
    static t_size *list;
    list = create_liste();
    t_size *p = list;
    
    //add node
    read(fd,buf,BUFF);
    write_in_node(list,buf);


    while((check_string(p->value)) > 0)
    {
        read(fd,buf,BUFF);
        addnode(buf,list);
        p = p->next;
    }
    if ((check_string(list->value))== 0)
    {
        //extract line
    }
    else
    return NULL;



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


#ifndef GNL
#define GNL

#define BUFF 10

typedef struct s_size
{
    char value[BUFF];
    struct s_size *next;
}t_size;


#endif
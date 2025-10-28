#ifndef POST_H
#define POST_H

#include "comment.h"

//structure for a Post node
typedef struct Post{
    char username[50];          //username of who created the post
    char caption[200];          //caption text
    struct Comment *comments;  //linnked list of comments
    struct Post *next;         //for linking post in the platform
} Post;

//Functions declerations
Post* createPost(char *username,char *caption);
void freePost(Post *post);

#endif

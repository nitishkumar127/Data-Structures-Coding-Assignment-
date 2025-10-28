#ifndef COMMENT_H
#define COMMENT_H

#include "reply.h"


//Structure for a Comment node
typedef struct Comment{
    char username[50];   
    char content[200];
    struct Reply *replies; //Pointer to list of replies
    struct Comment *next;  //pointer to next comment
} Comment;

//Function declerations
Comment* createComment(char *username,char *content);
void freeComment(Comment *comment);

#endif
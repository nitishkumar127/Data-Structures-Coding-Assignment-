#ifndef REPLY_H
#define REPLY_H


//Structure for a Reply node
typedef struct Reply{
    char username[50];    //Reply author
    char content[200];   //Reply text
    struct Reply *next;   //Pointer to next reply
} Reply;


//Functions declerations
Reply* createReply(char *username,char *content);;
void freeReply(Reply *reply);

#endif
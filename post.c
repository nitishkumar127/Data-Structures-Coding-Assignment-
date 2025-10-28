#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "post.h"


//Create a new Post node
Post* createPost(char *username,char *caption){
    Post *newPost=(Post*)malloc(sizeof(Post));
    if(!newPost) return NULL;
    strcpy(newPost->username,username);
    strcpy(newPost->caption,caption);
    newPost->comments=NULL;       //Initially no comments
    newPost->next=NULL;          //No next post yet
    return newPost;
}


//Frees a post and its comments
void freePost(Post *post){
    if(!post) return;
    Comment *curr=post->comments;
    while(curr){
        Comment *temp=curr;
        curr=curr->next;
        freeComment(temp);    //free all comments
    }
    free(post);
}

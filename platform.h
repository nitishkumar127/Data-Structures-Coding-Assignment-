#ifndef PLATFORM_H
#define PLATFORM_H

#include<stdbool.h>
#include "post.h"


//Structure for platform(global)
typedef struct Platform{
    Post *posts;          //Head of the post list
    Post *lastViewedPost; //Currently viewed post
} Platform;

//Global instance
extern Platform *platform;

//Function declerations
Platform* createPlatform();
bool addPost(char *username,char *caption);
bool deletePost(int n);
Post* viewPost(int n);
Post* currPost();
Post* nextPost();
Post* previousPost();
bool addComment(char *username,char *content);
bool deleteComment(int n);
Comment* viewComments();
bool addReply(char *username,char *content,int n);
bool deleteReply(int n,int m);

#endif
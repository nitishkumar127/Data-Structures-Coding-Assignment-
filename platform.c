#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "platform.h"

Platform *platform=NULL; //Global platform variable

//Creates a new Platform(only once)
Platform* createPlatform(){
    if(platform==NULL){
        platform=(Platform*)malloc(sizeof(Platform));
        platform->posts=NULL;
        platform->lastViewedPost=NULL;
    }
    return platform;
}


//Adds a new post to the platform
bool addPost(char *username,char *caption){
    Post *newPost=createPost(username,caption);
    if(!newPost) return false;

    newPost->next=platform->posts;
    platform->posts=newPost;
    platform->lastViewedPost=newPost;
    return true;
}

//Deletes nth post(1=most recent)
bool deletePost(int n){
    if(!platform->posts) return false;
    Post *curr=platform->posts;
    Post *prev=NULL;
    for(int i=1;curr && i<n;i++){
        prev=curr;
        curr=curr->next;
    }
    if(!curr) return false;

    if(prev) prev->next=curr->next;
    else platform->posts=curr->next;

    freePost(curr);
    if(platform->posts){
        platform->lastViewedPost=platform->posts;
    }else{
        platform->lastViewedPost=NULL;
    }

        return true;
    
}

//Views nth post
Post* viewPost(int n){
    Post *curr=platform->posts;
    for(int i=1;curr && i<n;i++)
    curr=curr->next;
    if(!curr) return NULL;
    platform->lastViewedPost=curr;
    return curr;
}

//Return current post
Post* currPost(){
    return platform->lastViewedPost;
}

//Moves to next older post
Post* nextPost(){
    if(!platform->lastViewedPost || !platform->lastViewedPost->next)
    return NULL;
    platform->lastViewedPost=platform->lastViewedPost->next;
    return platform->lastViewedPost;
}

//Moves to previous newer post
Post* previousPost(){
    if(!platform->posts || !platform->lastViewedPost) return NULL;
    if(platform->lastViewedPost==platform->posts) return platform->posts;
    Post *curr=platform->posts;
    while(curr && curr->next!=platform->lastViewedPost)
        curr=curr->next;
        if(!curr) return NULL;
        platform->lastViewedPost=curr;
        return curr;
}

//Adds comment to current post
bool addComment(char* username,char *content){
    if(!platform->lastViewedPost) return false;
    Comment *newComment=createComment(username,content);
    if(!newComment) return false;
    if(!platform->lastViewedPost->comments){
      platform->lastViewedPost->comments=newComment;
    }else{
        Comment *c=platform->lastViewedPost->comments;
        while(c->next) c=c->next;
        c->next=newComment;
    }
    return true;
}


//Deletes nth comment of current post
bool deleteComment(int n){
    if(!platform->lastViewedPost || !platform->lastViewedPost->comments)
        return false;

        Comment *curr=platform->lastViewedPost->comments;
        Comment *prev=NULL;
        for(int i=1;curr && i<n;i++){
            prev=curr;
            curr=curr->next;
        }
        if(!curr) return false;

        if(prev) prev->next=curr->next;
        else
        platform->lastViewedPost->comments=curr->next;

        freeComment(curr);
        return true;
}


//Returns list of comments
Comment* viewComments(){
    if(!platform->lastViewedPost) return NULL;

    return platform->lastViewedPost->comments;
}


//Add reply to nth comment
bool addReply(char *username,char *content,int n){
    if(!platform->lastViewedPost || !platform->lastViewedPost->comments)
     return false;

     Comment *c=platform->lastViewedPost->comments;
     for(int i=1;c && i<n;i++)
        c=c->next;
        if(!c) return false;


        Reply *newReply=createReply(username,content);
        if(!newReply) return false;

       if(!c->replies){
           c->replies=newReply;
       }else{
        Reply *r=c->replies;
        while(r->next) r=r->next;
        r->next=newReply;
       }
       return true;
}


//Deletes mth reply of nth comment
bool deleteReply(int n,int m){
    if(!platform->lastViewedPost) return false;

    Comment *c=platform->lastViewedPost->comments;
    for(int i=1;c && i<n;i++) c=
    c->next;
    if(!c || c->replies) return false;

    Reply *r=c->replies;
    Reply *prev=NULL;
    for(int i=1;r && i<m;i++){
        prev=r;
        r=r->next;
    }

    if(!r) return false;

    if(prev) prev->next=r->next;
    else c->replies=r->next;
    freeReply(r);
    return true;
}
#include <stdio.h>
#include <string.h>
#include "platform.h"

int main(){
    createPlatform();  //Initialize platform
    char command[50];
    char username[50],caption[200],content[200];
    int n,m;

    //Loop until EOF
    while(scanf("%s", command) != EOF) {

        //Hndle "create platform"
        if(strcmp(command, "create")==0) {
            scanf("%s", command);
            if(strcmp(command, "platform")==0)
                createPlatform();

       //Handle add commands
        } else if (strcmp(command, "add")==0) {
            scanf("%s", command);
            if(strcmp(command, "post")==0) {
                scanf("%s %s", username, caption);
                addPost(username, caption);
            } else if(strcmp(command, "comment")==0) {
                scanf("%s %s", username, content);
                addComment(username, content);
            } else if(strcmp(command, "reply")==0) {
                scanf("%s %s %d",username,content,&n);
                addReply(username,content,n);
            }

       //Handle delete commands
        } else if(strcmp(command, "delete")==0) {
            scanf("%s", command);
            if (strcmp(command, "post")==0) {
                scanf("%d",&n);
                deletePost(n);
            } else if(strcmp(command, "comment")==0) {
                scanf("%d",&n);
                deleteComment(n);
            } else if(strcmp(command, "reply")==0) {
                scanf("%d %d",&n,&m);
                deleteReply(n,m);
            }

      //Handle view commands
        } else if (strcmp(command, "view")==0) {
            scanf("%s", command);
            if (strcmp(command, "post")==0) {
                scanf("%d",&n);
                Post *p=viewPost(n);
                if(p) printf("%s %s\n", p->username, p->caption);
                else printf("Post not found\n");
            } else if(strcmp(command, "comments")==0) {
                Comment *c=viewComments();
                while(c) {
                    printf("%s %s\n", c->username, c->content);
                    Reply *r = c->replies;
                    while(r) {
                        printf("   %s %s\n", r->username, r->content);
                        r=r->next;
                    }
                    c=c->next;
                }
            }


    //Handle current/next/previous navigation
        } else if (strcmp(command, "current")==0){
            Post *p=currPost();
            if (p) printf("%s %s\n", p->username, p->caption);
            else printf("No post available\n");

        } else if(strcmp(command, "next")==0){
            Post *p=nextPost();
            if (p) printf("%s %s\n", p->username, p->caption);
            else printf("Next post does not exist\n");

        } else if(strcmp(command, "previous") == 0){
            Post *p=previousPost();
            if(p) printf("%s %s\n", p->username, p->caption);
            else printf("Previous post does not exist\n");
        }
    }
    return 0;
}
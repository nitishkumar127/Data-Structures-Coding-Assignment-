#include<stdio.h>
#include<stdlib.h>
#include<math.h>

//Structure for Tree Node
typedef struct tree_Node{
   struct tree_Node* left;
   struct tree_Node* right;
} tree_Node;

//Build Binary Tree from Level Order
tree_Node* build_Tree(int *arr,int n){
    if(n==0 || arr[0]==0){
        return NULL;
    }

    tree_Node **nodes=malloc(n*sizeof(tree_Node*));
    for(int i=0;i<n;i++){
        nodes[i]=(arr[i]==1)?calloc(1,sizeof(tree_Node)):NULL;
    }

   int j=1;
   for(int i=0;i<n && j<n;i++){
    if(!nodes[i]){
        continue;
    }
        if(j<n){
            nodes[i]->left=nodes[j++];
        }
        if(j<n){
            nodes[i]->right=nodes[j++];
        }
    }
   

    tree_Node* root=nodes[0];
    free(nodes);
    return root;
}


//DFS to find minimum phones
//0=needs phone
//1=has phone
//2=covered
int dfs_MinimumPhones(tree_Node* root,int *phones){
    if(!root){
        return 2;
    }

    int left=dfs_MinimumPhones(root->left,phones);
    int right=dfs_MinimumPhones(root->right,phones);
    if(left==0||right==0){
        (*phones)++;
        return 1; //phone placed here
    }

    if(left==1||right==1){
        return 2; //covered by child;
    }

    return 0; //needs phone
   
}

int min_Phones(tree_Node *root){
    int phones=0;
    if(dfs_MinimumPhones(root,&phones)==0){
        phones++;
    }
    return phones;
}

//Prime Generation
int isPrime(int n){
    if(n<2){
        return 0;
    }
    if(n==2||n==3){
        return 1;
    }
    if(n%2==0||n%3==0){
        return 0;
    }
    for(int i=5;i*i<=n;i+=6){
        if(n%i==0||n%(i+2)==0){
            return 0;
        }
    }
    return 1;
}

void generate_Primes(int *primes,int m){
    int count=0;
    int num=2;
    while(count<m){
        if(isPrime(num)){
            primes[count++]=num;
        }
        num++;
    }
}


//Count Cacti Pairs outside [l,r]
long long countPairs_Outside(int *primes,int m,int l,int r){
    long long out=0;
    for(int i=0;i<m;i++){
        for(int j=i+1;j<m;j++){
            int cacti=primes[i]^primes[j];
            if(cacti<l||cacti>r){
                out++;
            }
        }
    }
    return out;
}


void freeTree(tree_Node *r){
    if(!r) return;
    freeTree(r->right);
    freeTree(r->left);
    free(r);
}

int main(){
    int n;
    if(scanf("%d",&n)!=1){
        return 0;
    }

    int *arr=(int*)malloc(n*sizeof(int));
    for(int i=0;i<n;i++){
        scanf("%d",&arr[i]);
    }

    tree_Node *root=build_Tree(arr,n);
    int m=min_Phones(root);
    printf("%d\n",m);


    int l,r;
    if(scanf("%d %d",&l,&r)==2){
        int *primes=malloc(m*sizeof(int));
        generate_Primes(primes,m);

        printf("%lld\n",countPairs_Outside(primes,m,l,r));
        free(primes);
    }

    freeTree(root);
    free(arr);
    return 0;
}




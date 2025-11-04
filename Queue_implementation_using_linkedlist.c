#include<stdio.h>
#include<stdlib.h>
struct node{
	int data ;
	struct node * next;
};
typedef struct node Node;
Node * head = NULL;
Node *tail= NULL;
int size=0;
void enqueue (int val){
	Node * newnode = (Node * ) malloc (sizeof (Node));
	newnode->data=val;
	newnode->next = NULL;
	if (head== NULL && tail == NULL){
		head= newnode ;
		tail= newnode ;
	}
	else {
		tail->next= newnode;
		tail=newnode;
	}
	size++;
	
}
void dequeue(){
	
	if (head== NULL && tail== NULL) printf("NO nodes\n");
    else if (head->next== NULL){
        head=NULL;
        tail=NULL;
    }
	else {
		head=head->next;
	}
	size--;
}
void get_front(){
	if (head== NULL) printf("No nodes\n"); 
	else {
		printf("%d is at front\n",head->data);
	}
}
void get_rear(){
	if (tail== NULL) printf("No nodes\n");
	else {
		printf("%d is at tail or rear\n",tail->data);
	}
}
void get_size(){
	printf("%d is the size of the queue\n",size);
}
int main (){
	int ch;
	while (1){
		printf("=====Enter=====\n1. Enqueue\n2. Dequeue\n3. get_front.\n4. get_rear\n5. get_size\nAny other no to exit\n");
		scanf("%d",&ch);
		if (ch==1 ){
			int val;
			printf("Enter a number to be inserted :");
			scanf("%d",&val);
			enqueue(val);
		}
		else if (ch==2){
			dequeue();
		}
		else if (ch== 3){
			get_front();
		}
		else if (ch== 4) {
			get_rear();
		}
		else if (ch==5){
			get_size();
		}
		else {
			break;
		}
	} 
}
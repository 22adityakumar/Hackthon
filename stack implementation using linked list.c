#include<stdio.h>
#include<stdlib.h>
 
struct node{
	int data;
	struct node *next;
};
 
typedef struct node node;
node *head=NULL;
int size;
int top=-1;

void PUSH(int val){
	if(top == size-1){
		printf("Stack is full\n");
		return;
	}
	node *newnode=(node*)malloc(sizeof(node));
	newnode->data=val;
	newnode->next=NULL;
	if(head==NULL){
		head=newnode;
	}
	else{
		newnode->next=head;
		head=newnode;
	}
	top++;
}

void POP(){
	if(head==NULL){
		printf("STACK IS EMPTY\n");
		return ;
	}
		printf("%d is popped out of stack\n",head->data);
		head=head->next;
		top--;
		
}

void display(){
	if(head == NULL){
		printf("STACK IS EMPTY\n");
	} else {
		node *temp=head;
		while (temp!= NULL){
			printf("%d ", temp->data);
			temp= temp->next;
		}
		printf("\n");
	}
}

int peek() {
    if (head == NULL) {
        printf("STACK IS EMPTY\n");
        return -1;  // Returning -1 to indicate stack is empty
    } else {
        return head->data;
    } 
}

int isEmpty() {
    return head == NULL;
}

int get_size() {
    return top + 1;
}


int main() {
    printf("Enter the size of the stack: ");
    scanf("%d", &size);
    int ch;
    while (1) {
        printf("=====Enter=====\n1. PUSH\n2. POP\n3. Display\n4. Peek\n5. Is_Empty\n6. Get_Size\n7. Exit\n");
        scanf("%d", &ch);
        if (ch == 1) {
            int val;
            printf("Enter the value for the node: ");
            scanf("%d", &val);
            PUSH(val);
        } else if (ch == 2) {
            POP();
        } else if (ch == 3) {
            display();
        } else if (ch == 4) {
            int topValue = peek();
            if (topValue != -1) {
                printf("Top element is %d\n", topValue);
            }
        } else if (ch == 5) {
            if (isEmpty()) {
                printf("STACK IS EMPTY\n");
            } else {
                printf("STACK IS NOT EMPTY\n");
            }
        } else if (ch == 6) {
            printf("Stack size is %d\n", get_size());
        } else {
            break;
        }
    }
    return 0;
}b
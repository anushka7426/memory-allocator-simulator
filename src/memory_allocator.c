#include<stdio.h>
#include<stdlib.h>

#define FIRST_FIT 1
#define BEST_FIT 2

int strategy=FIRST_FIT;

#define HEAP_SIZE 1000

char heap[HEAP_SIZE];

typedef struct Block {
    int start;          
    int size;           
    int free;         
    struct Block* next; 
}Block;

Block* head=NULL;

void init_heap() {
    head=(Block*)malloc(sizeof(Block));
    head->start=0;
    head->size=HEAP_SIZE;
    head->free=1;
    head->next=NULL;
}

void display() {
    Block* temp=head;
    printf("Heap Blocks:\n");
    while(temp!=NULL) {
        printf("Start offset : %d | Size : %d | Status : %s\n",temp->start,temp->size,temp->free?"Free":"Allocated");
        temp=temp->next;
    }
    printf("\n");
}

void* allocate(int size) {
    if(size<=0) {
        printf("Invalid size\n");
        return NULL;
    }
    if(size>HEAP_SIZE) {
        printf("Cannot allocate more than heap size\n");
        return NULL;
    }
    Block* temp=head;
    Block* best=NULL;
    if(strategy==FIRST_FIT) {
        while(temp!=NULL) {
            if(temp->free && temp->size>=size) {
                break;
            }
            temp=temp->next;
        }
    }
    else if(strategy==BEST_FIT) {
        int minSize=HEAP_SIZE+1;
        while(temp!=NULL) {
            if(temp->free && temp->size>=size && temp->size<minSize) {
                best=temp;
                minSize=temp->size;
            }
            temp=temp->next;
        }
        temp=best;
    }
    if(temp==NULL) {
        printf("Allocation failed Not enough free memory\n");
        return NULL;
    }
    if(temp->size>size) {
        Block* newBlock=(Block*)malloc(sizeof(Block));
        newBlock->start=temp->start+size;
        newBlock->size=temp->size-size;
        newBlock->free=1;
        newBlock->next=temp->next;
        temp->next=newBlock;
        temp->size=size;
    }
    temp->free=0;
    void* ptr=(void*)(heap+temp->start); 
    printf("Allocated %d bytes\n",size);
    printf("Heap offset : %d\n",temp->start);
    printf("Pointer address : %p\n",ptr);
    return ptr; 
}

void merge_free() {
    Block* temp=head;
    while(temp!=NULL && temp->next!=NULL) {
        if(temp->free && temp->next->free) {
            Block* nextBlock=temp->next;
            temp->size+=nextBlock->size;
            temp->next=nextBlock->next;
            free(nextBlock);
        }
        else {
            temp=temp->next;
        }
    }
}

void free_block(void* ptr) {
    if(ptr==NULL) {
        printf("Invalid pointer\n");
        return;
    }
    int addr=(char*)ptr-heap;
    Block* temp=head;
    while(temp!=NULL) {
        if(temp->start==addr) {
            if(temp->free) {
                printf("Block is already free\n");
                return;
            }
            temp->free=1;
            printf("Memory freed successfully\n");
            printf("Freed offset : %d\n",addr);
            printf("Pointer Address : %p\n",ptr);
            merge_free();
            return;
        }
        temp=temp->next;
    }
    printf("Invalid pointer address\n");
}

int main() {
    int flag,choice,size,offset;
    void* ptr;

    init_heap();
    do {
        printf("1.First fit\n");
        printf("2.Best fit\n");
        printf("Choose Allocation strategy:");
        scanf("%d",&strategy);
        if(strategy!=FIRST_FIT && strategy!=BEST_FIT) {
            printf("Invalid choice : Please enter 1 or 2\n");
        }
    }while(strategy!=FIRST_FIT && strategy!=BEST_FIT);
    printf("\n");
    flag=1;
    while(flag) {
        printf("1.Allocate memory\n");
        printf("2.Free memory\n");
        printf("3.Display heap\n");
        printf("4.Exit\n");
        printf("Enter choice:");
        scanf("%d",&choice);
        printf("\n");
        switch(choice) {
            case 1:
                printf("Enter size to allocate:");
                scanf("%d",&size);
                ptr=allocate(size);
                printf("\n");
                break;
            case 2:
                printf("Enter heap offset to free:");
                scanf("%d",&offset);
                if(offset<0 || offset>=HEAP_SIZE) {
                    printf("invalid offset\n");
                }
                else {
                    free_block(&heap[offset]);
                }
                printf("\n");
                break;
            case 3:
                display();
                printf("\n");
                break;
            case 4:
                printf("Exiting..\n");
                flag=0;
                printf("\n");
                break;
            default:
                printf("Invalid choice\n");
                printf("\n");
        }
    }
    return 0;
}
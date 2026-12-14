#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct{
char productname[50];
int quantity;
float price;
} product_data;
int accept_item(product_data *temp, int *count){
        printf("\nEnter product Name:");
        if(scanf(" %49[^\n]",temp[*count].productname)!=1) return 1;
        printf("Enter Quantity:");
        if(scanf("%d",&temp[*count].quantity)!=1 || temp[*count].quantity<=0) return 1;
        printf("Enter Price:");
        if(scanf("%f",&temp[*count].price)!=1 || temp[*count].price<=0) return 1;
        for(int i=0;i<*count;i++){
        if(strcmp(temp[i].productname,temp[*count].productname)==0){
                temp[i].quantity+=temp[*count].quantity;
                return 0;
                }
        }
        (*count)++;
        return 0;
}
void removeItem(product_data *temp,int *count){
        int index, counter=1;
        do{
                if(*count==0){
                        printf("No more items can be removed, please add more items for your bill");
                        return;
                }
                for(int i=0;i<*count;i++){
                printf("%d:%s\n",i,temp[i].productname);
                }
                again:
                printf("Which item do you want removed? Enter item index number:");
                scanf("%d",&index);
                if(index>=*count || index<0){
                printf("\nIncorrect index number,try again");
                goto again;
                }
                for(int i=index;i<*count-1;i++){
                temp[i]=temp[i+1];
                }
                (*count)--;
                printf("Do you want to remove more items?(1==YES/0==NO)");
                scanf("%d",&counter);
        }while(counter);
}
void print_bill(product_data *temp, int count){
        double sum=0;
        printf("\n\tImperia Supermarkets");
        if(count==0){
        printf("\nNo Items purchased");
        return;
        }
        printf("\n\t\tBILL SUMMARY\n_________________________________________________________\n");
        printf("%-24s %10s %10s %10s\n","Product Name","Quantity","Price","Total");
        for(int i=0;i<count;i++){
        sum += temp[i].quantity*temp[i].price;
        printf("%-24s",temp[i].productname);
        printf("%10d",temp[i].quantity);
        printf("%12.2f",temp[i].price);
        printf("%12.2f\n",temp[i].price*temp[i].quantity);
        }
        printf("_________________________________________________________");
        printf("\n\tTotal amount:%.2f",sum);
}
int main(void){
        int capacity=2,count=0,condition,i;
        product_data *session=malloc(capacity*sizeof(*session));
        if(session==NULL){
        return -1;
        }
        printf("Welcome to Imperia Supermarkets, what would you like to purchase today?");
        while(1){
        if(count==capacity){
        capacity*=2;
        product_data *temp=realloc(session,capacity*sizeof(*temp));
        if(temp==NULL){
        free(session);
        return -1;
        }
        session=temp;
        }
        if(accept_item(session,&count)){
        free(session);
        return -1;
        }
        printf("\nDo you want to remove an item?(1==YES/0==NO):");
        scanf("%d",&i);
        if(i==1){
        removeItem(session,&count);
        }
        printf("\nDo you want to add more items?(1==YES/0==NO)");
        if(scanf("%d",&condition)!=1 || condition==0){
        break;
        }
        }
        print_bill(session,count);
        free(session);
        return 0;
}
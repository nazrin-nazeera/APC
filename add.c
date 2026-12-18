#include "apc.h"

int addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    
    node* temp1=tail1;
    node* temp2=tail2;
    int num1,num2,sum,value;
    int carry = 0;
    while(temp1!=NULL || temp2!=NULL)
    {
        num1=0,num2=0;
        if(temp1!=NULL)
        {
            num1=temp1->data;
        }
        if(temp2!=NULL)
        {
            num2=temp2->data;
        }
        sum=num1+num2+carry;
        value=sum%10;
        carry=sum/10;

        if(insert_first(headR, tailR, value) == FAILURE)
        {
            return FAILURE;
        }
        if(temp1!=NULL)
            temp1=temp1->prev;
        if(temp2!=NULL)
            temp2=temp2->prev;

    }
    if(carry!=0)
    {
        if(insert_first(headR, tailR, carry) == FAILURE)
        {
            return FAILURE;
        }
    }
    return SUCCESS;
}
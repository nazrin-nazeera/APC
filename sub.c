#include "apc.h"

int subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;
    int num1,num2;
    int borrow_flag=0,value;
    while(temp1!=NULL )
    {
        num1=0,num2=0;
        num1=temp1->data;
        if(temp2!=NULL)
        {
            num2=temp2->data;
        }
        if(borrow_flag==1)
        {
            num1=num1-1;
            borrow_flag = 0;
        }
        if(num1<num2)
        {
            num1=num1+10;
            borrow_flag=1;
        }
        value=num1-num2;
        if(insert_first(headR, tailR, value) == FAILURE)
        {
            return FAILURE;
        }
        temp1=temp1->prev;
        if(temp2!=NULL)
        {
            temp2=temp2->prev;
        }
        
    }
    remove_pre_zeros(headR);
    return SUCCESS;
}

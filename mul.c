#include "apc.h"

int multiplication(node *tail1, node *tail2, node **headR1, node **tailR1)
{
    node* temp1=tail1,*temp2=tail2,*headR2=NULL,*tailR2=NULL,*head_AR=NULL,*tail_AR=NULL;
    int i,zeros=0,num1,num2,mult,value,carry=0,count=0;
    while(temp2!=NULL)
    {
        for(i=0;i<zeros;i++)
        {
            if(insert_first(&headR2, &tailR2, 0) == FAILURE)
            {
                delete_list(&headR2, &tailR2);
                return FAILURE;
            }
        }
        carry=0;
        while(temp1!=NULL)
        {
            num1=temp1->data;
            num2=temp2->data;
            mult=(num1*num2)+carry;
            value=mult%10;
            carry=mult/10;
            if(count==0)
            {
                if(insert_first(headR1, tailR1, value) == FAILURE)
                {
                    delete_list(&headR2, &tailR2);
                    return FAILURE;
                }
                
            }
            if(count!=0)
            {
                if(insert_first(&headR2, &tailR2, value) == FAILURE)
                {
                    delete_list(&headR2, &tailR2);
                    return FAILURE;
                }
                
            }
            temp1=temp1->prev;
            if(temp1==NULL && carry!=0)
            {
                if(count==0)
                {
                    if(insert_first(headR1, tailR1, carry) == FAILURE)
                    {
                        delete_list(&headR2, &tailR2);
                        return FAILURE;
                    }
                    
                }
                if(count!=0)
                {
                    if(insert_first(&headR2, &tailR2, carry) == FAILURE)
                    {
                        delete_list(&headR2, &tailR2);
                        return FAILURE;
                    }
                    
                }
            }
            if(count>0 && temp1==NULL)
            {
                if(addition(*tailR1, tailR2, &head_AR, &tail_AR) == FAILURE)
                {
                    delete_list(&headR2, &tailR2);
                    delete_list(&head_AR, &tail_AR);
                    return FAILURE;
                }
                delete_list(headR1,tailR1);
                delete_list(&headR2,&tailR2);
                *headR1=head_AR;
                *tailR1=tail_AR;
                head_AR=NULL;
                tail_AR=NULL;
            }
        }
        temp2=temp2->prev;
        temp1=tail1;
        zeros++;
        count++;

    }
    remove_pre_zeros(headR1);
    return SUCCESS;

}

#include "apc.h"

int division(node *head1, node *head_OPR2,node *tail_OPR2, node **headR, node **tailR)
{
    node *head_OPR1 = NULL,*tail_OPR1=NULL,*head_SR=NULL,*tail_SR=NULL;
    node *temp=head1;
    int sub_count=0;
    if(insert_last(&head_OPR1, &tail_OPR1, temp->data) == FAILURE)
    {
        return FAILURE;
    }
    while(compare_list(head_OPR1,head_OPR2)==OPERAND2)
    {
        temp=temp->next;
        if(insert_last(&head_OPR1, &tail_OPR1, temp->data) == FAILURE)
        {
            delete_list(&head_OPR1, &tail_OPR1);
            return FAILURE;
        }
    }
    while(temp!=NULL)
    {
        sub_count=0;
        while(compare_list(head_OPR1,head_OPR2)==OPERAND1 || compare_list(head_OPR1,head_OPR2)==SAME)
        {
            if(subtraction(tail_OPR1, tail_OPR2, &head_SR, &tail_SR) == FAILURE)
            {
                delete_list(&head_OPR1, &tail_OPR1);
                delete_list(&head_SR, &tail_SR);
                return FAILURE;
            }
            sub_count++;
            delete_list(&head_OPR1,&tail_OPR1);
            head_OPR1=head_SR;
            tail_OPR1=tail_SR;
            head_SR=NULL,tail_SR=NULL;

        }
        if(insert_last(headR, tailR, sub_count) == FAILURE)
        {
            delete_list(&head_OPR1, &tail_OPR1);
            return FAILURE;
        }
        temp=temp->next;
        if(temp!=NULL)
        {
            if(insert_last(&head_OPR1, &tail_OPR1, temp->data) == FAILURE)
            {
                delete_list(&head_OPR1, &tail_OPR1);
                return FAILURE;
            }
        }
        remove_pre_zeros(&head_OPR1);
    }
    delete_list(&head_OPR1, &tail_OPR1);
    return SUCCESS;
}

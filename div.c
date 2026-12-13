#include "apc.h"

void division(node *head1, node *head_OPR2,node *tail_OPR2, node **headR, node **tailR)
{
    node *head_OPR1 = NULL,*tail_OPR1=NULL,*head_SR=NULL,*tail_SR=NULL;
    node *temp=head1;
    int sub_count=0;
    insert_last(&head_OPR1,&tail_OPR1,temp->data);
    while(compare_list(head_OPR1,head_OPR2)==OPERAND2)
    {
        temp=temp->next;
        insert_last(&head_OPR1,&tail_OPR1,temp->data);
    }
    while(temp!=NULL)
    {
        sub_count=0;
        while(compare_list(head_OPR1,head_OPR2)==OPERAND1 || compare_list(head_OPR1,head_OPR2)==SAME)
        {
            subtraction(tail_OPR1,tail_OPR2,&head_SR,&tail_SR);
            sub_count++;
            delete_list(&head_OPR1,&tail_OPR1);
            head_OPR1=head_SR;
            tail_OPR1=tail_SR;
            head_SR=NULL,tail_SR=NULL;

        }
        insert_last(headR,tailR,sub_count);
        temp=temp->next;
        if(temp!=NULL)
        {
            insert_last(&head_OPR1,&tail_OPR1,temp->data);
        }
        remove_pre_zeros(&head_OPR1);
    }
}

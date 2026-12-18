#include "apc.h"
void sign_check(node* head1,node* head2,char* oper1,char* oper2,char* operator,int* oper_flag,int* sign_flag)
{
    char sign= operator[0];
    int i=0;
    int first_neg=0;
    if(oper1[i] == '-')
    {
        first_neg=1;
    }
    i=0;
    int second_neg=0;
    if(oper2[i] == '-')
    {
        second_neg=1;
    }
    if(head1->data == 0)
    {
        first_neg=0;
    }
    if(head2->data == 0)
    {
        second_neg=0;
    }
    if(sign=='+')
    {
        if(first_neg == 0 && second_neg == 1)
        {
            *oper_flag=1;
             if(compare_list(head1,head2)==OPERAND2)
            {
                *sign_flag=1;
            }
            else if(compare_list(head1,head2)==OPERAND1)
            {
                *sign_flag=0;
            }
        }
        else if(first_neg == 1 && second_neg == 0)
        {
            *oper_flag=1;
            if(compare_list(head1,head2)==OPERAND2)
            {
                *sign_flag=0;
            }
            else if(compare_list(head1,head2)==OPERAND1)
            {
                *sign_flag=1;
            }
            
        }
        else if(first_neg==1 && second_neg==1)
        {
            *oper_flag=0;
            *sign_flag=1;
        }
        else
        {
            *oper_flag=0;
            *sign_flag=0;
        }
    }
    if(sign=='-')
    {
        if(first_neg==0 && second_neg==1)
        {
            *oper_flag=0;
            *sign_flag=0;
        }
        else if(first_neg==1 && second_neg==0)
        {
            *oper_flag=0;
            *sign_flag=1;
        }
        else if(first_neg==1 && second_neg==1)
        {
            *oper_flag=1;
            if(compare_list(head1,head2)==OPERAND2)
            {
                *sign_flag=0;
            }
            else if(compare_list(head1,head2)==OPERAND1)
            {
                *sign_flag=1;
            }
        }
        else
        {
            *oper_flag=1;
            if(compare_list(head1,head2)==OPERAND2)
            {
                *sign_flag=1;
            }
            else if(compare_list(head1,head2)==OPERAND1)
            {
                *sign_flag=0;
            }
        }
    
    }
    if(sign=='x' || sign=='X')
    {
        *oper_flag=2;
        if(first_neg==0 && second_neg==0)
        {
            *sign_flag=0;
        }
        else if(first_neg==0 && second_neg==1)
        {
            *sign_flag=1;
        }
        else if(first_neg==1 && second_neg==0)
        {
            *sign_flag=1;
        }
        else
        {
            *sign_flag=0;
        }
        if(head1->data==0 || head2->data==0)
        {
            *sign_flag=0;
        }

    }
    if(sign=='/')
    {
        *oper_flag=3;
        if(first_neg==0 && second_neg==0)
        {
            *sign_flag=0;
        }
        else if(first_neg==0 && second_neg==1)
        {
            *sign_flag=1;
        }
        else if(first_neg==1 && second_neg==0)
        {
            *sign_flag=1;
        }
        else
        {
            *sign_flag=0;
        }
        if(compare_list(head1,head2)==OPERAND2)
        {
            *sign_flag=0;
        }

    }

}
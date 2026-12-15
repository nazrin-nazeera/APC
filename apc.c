#include "apc.h"

// Function definitions
int cla_validation(int argc,char* argv[])
{
    int i,flag,start;
    if(argc!=4)
    {
        printf("Error : Invalid number of arguments\n");
        printf("Usage : ./a.out operand1 operator operand2\n");
        printf("Example : ./a.out 123 + 68\n");
        return FAILURE;
    }
    if(strlen(argv[2])!=1)
    {
        printf("Error : Operator must be a single character (+ - x X /)\n");
        return FAILURE;
    }
    if(argv[1][0] == '\0')
    {
        printf("Error : Operand 1 is empty\n");
        return FAILURE;
    }
    if(argv[3][0] == '\0')
    {
        printf("Error : Operand 2 is empty\n");
        return FAILURE;
    }
    if(argv[2][0]!='+' && argv[2][0]!='-' && argv[2][0]!='x' &&  argv[2][0]!='X'  && argv[2][0]!='/' )
    {
        printf("Error : Invalid operator '%s'. Use any one among + , - , x , X , /\n", argv[2]);
        return FAILURE;
    }

    // operand1 : only the first character can be a sign, rest must be digits
    start=0;
    if(argv[1][0]=='+' || argv[1][0]=='-')
    {
        start=1;
    }
    if(argv[1][start]=='\0')
    {
        printf("Error : Operand '%s' has no digits\n", argv[1]);
        return FAILURE;
    }
    for(i=start;argv[1][i]!='\0';i++)
    {
        if(argv[1][i] < '0' || argv[1][i] > '9')
        {
            printf("Error : Operand '%s' is not a valid number\n", argv[1]);
            return FAILURE;
        }
    }

    // operand2 : only the first character can be a sign, rest must be digits
    start=0;
    if(argv[3][0]=='+' || argv[3][0]=='-')
    {
        start=1;
    }
    if(argv[3][start]=='\0')
    {
        printf("Error : Operand '%s' has no digits\n", argv[3]);
        return FAILURE;
    }
    for(i=start;argv[3][i]!='\0';i++)
    {
        if (argv[3][i] <'0' || argv[3][i] >'9')
        {
            printf("Error : Operand '%s' is not a valid number\n", argv[3]);
            return FAILURE;
        }
    }

    // division by zero (start still points after the sign of operand2)
    if(argv[2][0]=='/')
    {
        flag=1;
        for(i=start;argv[3][i]!='\0';i++)
        {
            if(argv[3][i]!='0')
            {
                flag=0;
            }
        }
        if(flag)
        {
            printf("OPERAND1 -> %s\n",argv[1]);
			printf("OPERATOR -> %s\n",argv[2]);
			printf("OPERAND2 -> %s\n",argv[3]);
			printf("\nRuntime error: divide by zero\n");
            return FAILURE;
        }
    }
    return SUCCESS;
}
void create_list(char *opr, node **head, node **tail)
{
    int i=0,data;

    // skip the sign,only digits will go into the list
    if(opr[0]=='+' || opr[0]=='-')
    {
        i=1;
    }
    for(i;opr[i]!='\0';i++)
    {
        data=opr[i]-'0';
        insert_last(head,tail,data);
    }
}
int insert_last(node **head, node **tail, int data)
{
    node* new=malloc(sizeof(node));
    if(new==NULL)
    {
        printf("Memory alloaction failed\n");
        return FAILURE;
    }
    new->data=data;
    new->prev=NULL;
    new->next=NULL;
    if(*head==NULL)
    {
        *head=new;
        *tail=new;
        return SUCCESS;
    }
    new->prev=*tail;
    (*tail)->next=new;
    *tail=new;
    return SUCCESS;
}
void remove_pre_zeros(node **head)
{
    node* temp= *head;
    while(temp!=NULL && temp->next!=NULL)
    {
        if(temp->data!=0)
        {
            break;
        }
        else
        {
            temp=temp->next;
            (free(temp->prev));
            temp->prev=NULL;
        }
    }
    *head=temp;
}
int insert_first(node **head, node **tail, int data)
{
    node* new=malloc(sizeof(node));
    if(new==NULL)
    {
        return FAILURE;
    }
    new->data=data;
    new->prev=NULL;
    new->next=NULL;
    if(*head==NULL)
    {
        *head=new;
        *tail=new;
        return SUCCESS;
    }
    new->next=*head;
    (*head)->prev=new;
    *head=new;
    return SUCCESS;
}
int delete_list(node **head, node **tail)
{

    if(*head==NULL)
    {
        return FAILURE;
    }
    node* temp=NULL;
    while(*head!=NULL)
    {
        temp=*head;
        *head=(*head)->next;
        free(temp);
    }
    *tail=NULL;
    return SUCCESS;
}
void print_list(node *head)
{
    	/* Cheking the list is empty or not */
	if (head == NULL)
	{
		printf("EMPTY");
	}
	else
	{
	    
	    while (head)		
	    {
		    /* Printing the list */
		    printf("%d", head -> data);

		    /* Travering in forward direction */
		    head = head -> next;
		    
	    }
    	
    }
}
int compare_list(node *head1, node *head2)
{
    int len1=list_len(head1);
    int len2=list_len(head2);
    if(len1>len2)
    {
        return OPERAND1;
    }
    if(len1<len2)
    {
        return OPERAND2;
    }
    if(len1==len2)
    {
        node* temp1=head1;
        node* temp2=head2;
        while(temp1!=NULL || temp2!=NULL)
        {
            if((temp1->data)>(temp2->data))
            {
                return OPERAND1;
            }
            if((temp1->data)<(temp2->data))
            {
                return OPERAND2;
            }
            if((temp1->data )== (temp2->data))
            {
                temp1=temp1->next;
                temp2=temp2->next;
            }

        }
        return SAME;
    }
}
int list_len(node *head)
{
    int count=0;
    node* temp=head;
    while(temp!=NULL)
    {
        count++;
        temp=temp->next;
    }
    return count;
}
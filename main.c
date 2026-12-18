#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;
    // Validation
    if (cla_validation(argc, argv) == FAILURE)
    {
		return FAILURE;
    }
	
    // Create 2 lists of operands
	if (create_list(argv[1], &head1, &tail1) == FAILURE)
	{
		delete_list(&head1, &tail1);
		return FAILURE;
	}

	if (create_list(argv[3], &head2, &tail2) == FAILURE)
	{
		delete_list(&head1, &tail1);
		delete_list(&head2, &tail2);
		return FAILURE;
	}
	// Remove pre zeros
	remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);
	char oper = argv[2][0];
	int oper_flag=0,sign_flag=0,ret;

	sign_check(head1,head2,argv[1],argv[3],argv[2],&oper_flag,&sign_flag);

	if(oper_flag==0)
	{
		oper = '+';
	}
	else if(oper_flag==1)
	{
		oper= '-';
	}
	else if(oper_flag==2)
	{
		oper = argv[2][0];
	}
	else
	{
		oper = '/';
	}

    switch(oper)
    {
	case '+':
	    if(addition(tail1, tail2, &headR, &tailR) == FAILURE)
        {
			delete_list(&head1, &tail1);
			delete_list(&head2, &tail2);
			delete_list(&headR, &tailR);
			return FAILURE;
        }
		printf("OPERAND1 -> %s\n",argv[1]);
		printf("OPERATOR -> %s\n",argv[2]);
		printf("OPERAND2 -> %s\n",argv[3]);
		printf("\nRESULT -> ");
		if(sign_flag==1)
		{
			printf("-");
			print_list(headR);
		}
		else
	    	print_list(headR);
		
		printf("\n");
	    break;

	case '-':
		ret= compare_list(head1,head2);
		if(ret==OPERAND1)
		{
			if(subtraction(tail1,tail2,&headR,&tailR) == FAILURE)
			{
				delete_list(&head1, &tail1);
				delete_list(&head2, &tail2);
				delete_list(&headR, &tailR);
				return FAILURE;
			}

		}
		if(ret==OPERAND2)
		{
			if(subtraction(tail2,tail1,&headR,&tailR) == FAILURE)
			{
				delete_list(&head1, &tail1);
				delete_list(&head2, &tail2);
				delete_list(&headR, &tailR);
				return FAILURE;
			}
			
		}
		if(ret==SAME)
		{
			if(subtraction(tail2,tail1,&headR,&tailR) == FAILURE)
			{
				delete_list(&head1, &tail1);
				delete_list(&head2, &tail2);
				delete_list(&headR, &tailR);
				return FAILURE;
			}
		}
		printf("OPERAND1 -> %s\n",argv[1]);
		printf("OPERATOR -> %s\n",argv[2]);
		printf("OPERAND2 -> %s\n",argv[3]);
		printf("\nRESULT -> ");
		if(sign_flag==1)
		{
			printf("-");
			print_list(headR);
		}
		else
	    	print_list(headR);
		
		printf("\n");
	    break;

	case 'x':
	case 'X':
		if(multiplication(tail1, tail2, &headR, &tailR) == FAILURE)
		{
			delete_list(&head1, &tail1);
			delete_list(&head2, &tail2);
			delete_list(&headR, &tailR);
			return FAILURE;
		}
		printf("OPERAND1 -> %s\n",argv[1]);
		printf("OPERATOR -> %s\n",argv[2]);
		printf("OPERAND2 -> %s\n",argv[3]);
		printf("\nRESULT -> ");
		if(sign_flag==1)
		{
			printf("-");
			print_list(headR);
		}
		else
	    	print_list(headR);
		
		printf("\n");
	    break;

	case '/':
		ret= compare_list(head1,head2);
		if(ret == OPERAND2)
		{
			if(insert_last(&headR, &tailR, 0) == FAILURE)
			{
				delete_list(&head1, &tail1);
				delete_list(&head2, &tail2);
				delete_list(&headR, &tailR);
				return FAILURE;
			}
		}
		else 
		{
			if(division(head1,head2,tail2,&headR,&tailR) == FAILURE)
			{
				delete_list(&head1, &tail1);
				delete_list(&head2, &tail2);
				delete_list(&headR, &tailR);
				return FAILURE;
			}
		}
		printf("OPERAND1 -> %s\n",argv[1]);
		printf("OPERATOR -> %s\n",argv[2]);
		printf("OPERAND2 -> %s\n",argv[3]);
		printf("\nRESULT -> ");
		if(sign_flag==1)
		{
			printf("-");
			print_list(headR);
		}
		else
	    	print_list(headR);
		
		printf("\n");
	    break;
	  

	default:
	    printf("Invalid operator\n");
    }
	delete_list(&head1, &tail1);
	delete_list(&head2, &tail2);
	delete_list(&headR, &tailR);

	return SUCCESS;
}


#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>


typedef struct{
	int account_id;
	double balance;
	int transaction_count;
} Account;

#define NUM_ACCOUNTS 3
#define TRANSACTIONS_PER_TELLER 2
#define NUM_THREADS 4

// Global accounts array (shared resource)
Account accounts[NUM_ACCOUNTS];

//Thread function
void* teller_thread(void* arg){
	int teller_id = *(int*)arg;	//Cast void* to int* and dereference

	//Transaction Area
	for (int i = 0; i < TRANSACTIONS_PER_TELLER; i++){
		// Select random account
		int rand_account = rand() % NUM_ACCOUNTS;
		// Perform deposit or withdrawal
		if( rand() % 2 == 0){
			double amount = 100;
			usleep(5000);
			double temp = accounts[rand_account].balance;
			usleep(1000);
			temp += amount;
			usleep(1000);
			accounts[rand_account].balance = temp;
			printf("Teller %d: depositing $100 to account# %d\n", teller_id+1, rand_account);
		}else{
			double amount = 100;
			usleep(5000);
			double temp = accounts[rand_account].balance;
                        usleep(1000);
                        temp -= amount;
                        usleep(1000);
                        accounts[rand_account].balance = temp;
			printf("Teller %d: withdrawing $100 from account# %d\n", teller_id+1, rand_account);
		}
		// Has race conditions
		//printf("Teller %d: Transaction %d\n", teller_id+1, i+1);
	}
	pthread_exit(0);
	return NULL;
}

int main() {

srand(time(NULL));

//Creating threads (Appendix \ref{sec:voidpointer} for void* explanaiton)
pthread_t threads[NUM_THREADS];
int thread_ids[NUM_THREADS];

// creation of the accounts
for (int i = 0; i < NUM_ACCOUNTS; i++){
	accounts[i].account_id = i;
	accounts[i].balance = 1000;
	accounts[i].transaction_count = 0;
	}

//initialization of threads
for (int i = 0; i < NUM_THREADS; i++){
	thread_ids[i] = i;
	pthread_create(&threads[i], NULL, teller_thread, &thread_ids[i]);
	}
for (int i = 0; i < NUM_THREADS; i++){
	pthread_join(threads[i],NULL);
	}
for (int i = 0; i < NUM_ACCOUNTS; i++){
	printf("Account %d current balance: $%.2f\n", i, accounts[i].balance);
	}
}

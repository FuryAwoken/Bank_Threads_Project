#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>
#include <errno.h>

typedef struct{
	int account_id;
	double balance;
	int transaction_count;
	pthread_mutex_t lock;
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
			pthread_mutex_lock(&accounts[rand_account].lock);
			double temp = accounts[rand_account].balance;
			usleep(1000);
			temp += amount;
			usleep(1000);
			accounts[rand_account].balance = temp;
			printf("Teller %d: depositing $100 to account# %d\n", teller_id+1, rand_account);
			pthread_mutex_unlock(&accounts[rand_account].lock);
		}else{
			double amount = 100;
			usleep(5000);
			pthread_mutex_lock(&accounts[rand_account].lock);
			double temp = accounts[rand_account].balance;
                        usleep(1000);
                        temp -= amount;
                        usleep(1000);
                        accounts[rand_account].balance = temp;
			printf("Teller %d: withdrawing $100 from account# %d\n", teller_id+1, rand_account);
			pthread_mutex_unlock(&accounts[rand_account].lock);
		}
		//Error check (MOVE BACK INTO CRITICAL SECTION TO USE)
		//if(pthread_mutex_lock(&accounts[rand_account].lock) != 0){
		//perror("Failed to acquire lock");
		//return NULL;
		//}
	}
	pthread_exit(0);
	return NULL;
}

int main() {

srand(time(NULL));

// creation of the accounts
for (int i = 0; i < NUM_ACCOUNTS; i++){
        accounts[i].account_id = i;
	pthread_mutex_init(&accounts[i].lock, NULL);
        accounts[i].balance = 1000;
        accounts[i].transaction_count = 0;
        }

//Creating threads (Appendix \ref{sec:voidpointer} for void* explanaiton)
pthread_t threads[NUM_THREADS];
int thread_ids[NUM_THREADS];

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

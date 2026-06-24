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

typedef struct{
	int to;
	int from;
	int amount;
} Transfer;

#define NUM_ACCOUNTS 2
#define TRANSACTIONS_PER_TELLER 2
#define NUM_THREADS 2

// Global accounts array (shared resource)
Account accounts[NUM_ACCOUNTS];
Transfer transfers[2];
//transfer funtion
void transfer(int from_id, int to_id, double amount){
	printf("Thread %ld: Attempting to transfer from %d to %d\n",pthread_self(), from_id, to_id);

	pthread_mutex_lock(&accounts[from_id].lock);
	printf("Thread %ld: Locked account %d\n", pthread_self(), from_id);

		// simulation of processing delay
	usleep(100);
	printf("Thread %ld: Waiting for account %d\n", pthread_self(), to_id);
	pthread_mutex_lock(&accounts[to_id].lock);

		// if we get here no deadlock occured this time around
		// performs transaction between accounts
	accounts[from_id].balance -= amount;
	accounts[to_id].balance += amount;

	printf("Thread %ld: Transfer completed\n", pthread_self());

	pthread_mutex_unlock(&accounts[from_id].lock);
	pthread_mutex_unlock(&accounts[to_id].lock);
}

//Thread function
void* teller_thread(void* arg){
	Transfer* t = (Transfer*)arg;

        transfer(t->from, t->to, t->amount);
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

transfers[0].to = 1;
transfers[0].from = 0;
transfers[0].amount = 100;

transfers[1].to = 0;
transfers[1].from = 1;
transfers[1].amount = 33;

//Creating threads (Appendix \ref{sec:voidpointer} for void* explanaiton)
pthread_t threads[NUM_THREADS];
//int thread_ids[NUM_THREADS];

//initialization of threads
for (int i = 0; i < NUM_THREADS; i++){
	//thread_ids[i] = i;
	pthread_create(&threads[i], NULL, teller_thread, &transfers[i]);
	}
for (int i = 0; i < NUM_THREADS; i++){
	pthread_join(threads[i],NULL);
	}
for (int i = 0; i < NUM_ACCOUNTS; i++){
	printf("Account %d current balance: $%.2f\n", i, accounts[i].balance);
	}
}

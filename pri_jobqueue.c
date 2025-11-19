/*
 * Replace the following string of 0s with your student number
 * 210077111
 */
#include <stdlib.h>
#include <stdbool.h>
#include "pri_jobqueue.h"
#include <stdio.h>

/* 
 * TODO: you must implement this function that allocates a job queue and 
 * initialise it.
 * Hint:
 * - see job_new in job.c
 */
pri_jobqueue_t* pri_jobqueue_new() {
    
    pri_jobqueue_t* prijobqueue = malloc(sizeof(pri_jobqueue_t));
    
    pri_jobqueue_init(prijobqueue);
    
    return prijobqueue;
}

/* 
 * TODO: you must implement this function.
 */
void pri_jobqueue_init(pri_jobqueue_t* pjq) {
    
    pjq->buf_size = JOB_BUFFER_SIZE;
    pjq->size = 0;
    
    int i=0;
    
    for(i=0; i <JOB_BUFFER_SIZE; i++){
        job_init(&pjq->jobs[i]);
    }
    
    return;
}

/* 
 * TODO: you must implement this function.
 * Hint:
 *      - if a queue is not empty, and the highest priority job is not in the 
 *      last used slot on the queue, dequeueing a job will result in the 
 *      jobs on the queue having to be re-arranged
 *      - remember that the job returned by this function is a copy of the job
 *      that was on the queue
 */
job_t* pri_jobqueue_dequeue(pri_jobqueue_t* pjq, job_t* dst) {
    
    if(pjq == NULL){
        return NULL;
    }
        
    if(pri_jobqueue_is_empty(pjq)){
        return NULL;
    }
    
    pid_t pid = 0;
    unsigned int id = 0;
    unsigned int priority = 0;
    const char label [31];
    
    job_t* dqjob = job_new(pid, id, priority, label);
        
    if(dst == NULL){
        
        job_t* newjob = job_new(pid, id, priority, label);
        

    
    for(int i = 0; i<pjq->size; i++){
        if(&pjq->jobs[i].priority >0){
            job_copy(&pjq->jobs[i], dqjob);
        }
    }
    

    dst = job_copy(dqjob, newjob);

    job_init(dqjob);

    pjq->size -= 1;

    return newjob;
    }
    
    for(int i = 0; i<pjq->size; i++){
        if(&pjq->jobs[i].priority >0){
            job_copy(&pjq->jobs[i], dqjob);
        }
    }
    

    dst = job_copy(dqjob, dst);

    job_init(dqjob);

    pjq->size -= 1;

    return dst;
    
}
    


/* 
 * TODO: you must implement this function.
 * Hints:
 * - if a queue is not full, and if you decide to store the jobs in 
 *      priority order on the queue, enqueuing a job will result in the jobs 
 *      on the queue having to be re-arranged. However, it is not essential to
 *      store jobs in priority order (it simplifies implementation of dequeue
 *      at the expense of extra work in enqueue). It is your choice how 
 *      you implement dequeue (and enqueue) to ensure that jobs are dequeued
 *      by highest priority job first (see pri_jobqueue.h)
 * - remember that the job passed to this function is copied to the 
 *      queue
 */
void pri_jobqueue_enqueue(pri_jobqueue_t* pjq, job_t* job) {

    if(job == NULL || pjq == NULL){
        return;
    }
    
    if(job->priority <= 0){
        return;
    }

    if(pri_jobqueue_is_full(pjq)){
        return;
    }
    
    int insertat = 0;
    
    int i = 0;
    
    while(pjq->jobs[i].priority < job->priority && i < pjq->size){
        
        i += 1;
        
    }
    
    insertat = i;
    
    for(int c = pjq->size; c > insertat; c--){
        job_copy(&pjq->jobs[c - 1], &pjq->jobs[c]);
    }

    pjq->size += 1;

    job_copy(job, &pjq->jobs[insertat]);
    
}

   
/* 
 * TODO: you must implement this function.
 */
bool pri_jobqueue_is_empty(pri_jobqueue_t* pjq) {
    
    if(pjq == NULL){
        return true;
    }

    if(pjq->size == 0){
        return true;
    }
    
    return false;
}

/* 
 * TODO: you must implement this function.
 */
bool pri_jobqueue_is_full(pri_jobqueue_t* pjq) {
    
    if(pjq == NULL){
        return true;
    }
    
    if(pjq->size != JOB_BUFFER_SIZE){
        return false;
    }
    
    return true;
}

/* 
 * TODO: you must implement this function.
 * Hints:
 *      - remember that the job returned by this function is a copy of the 
 *      highest priority job on the queue.
 *      - both pri_jobqueue_peek and pri_jobqueue_dequeue require copying of 
 *      the highest priority job on the queue
 */
job_t* pri_jobqueue_peek(pri_jobqueue_t* pjq, job_t* dst) {
    
    if(pjq == NULL){
        return NULL;
    }
        
    if(pri_jobqueue_is_empty(pjq)){
        return NULL;
    }
    
    pid_t pid = 0;
    unsigned int id = 0;
    unsigned int priority = 0;
    const char label [31];

        
    job_t* dqjob = job_new(pid, id, priority, label);
        
    if(dst == NULL){
        
            
    job_t* newjob = job_new(pid, id, priority, label);
        
    
        for(int i = 0; i<pjq->size; i++){
            if(&pjq->jobs[i].priority >0){
                job_copy(&pjq->jobs[i], dqjob);
            }
        }
    

        dst = job_copy(dqjob, newjob);

        return newjob;
    }
    
    
    for(int i = 0; i<pjq->size; i++){
        if(&pjq->jobs[i].priority >0){
            job_copy(&pjq->jobs[i], dqjob);
        }
    }
    

    dst = job_copy(dqjob, dst);

    return dst;
}

/* 
 * TODO: you must implement this function.
 */
int pri_jobqueue_size(pri_jobqueue_t* pjq) {
    
    if(pjq == NULL){
        return 0;
    }
    
    return pjq->size;
}

/* 
 * TODO: you must implement this function.
 */
int pri_jobqueue_space(pri_jobqueue_t* pjq) {
    
    if(pjq == NULL){
        return 0;
    }
    
    return JOB_BUFFER_SIZE - pjq->size;
}

/* 
 * TODO: you must implement this function.
 *  Hint:
 *      - see pri_jobqeue_new
 */
void pri_jobqueue_delete(pri_jobqueue_t* pjq) {
    
    free(pjq);
    
    printf("\n");
    printf("\n");
    printf("\n");
    
    return;
}

/*
 * Replace the following string of 0s with your student number
 * 210077111
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "job.h"

/* 
 * DO NOT EDIT the job_new function.
 */
job_t* job_new(pid_t pid, unsigned int id, unsigned int priority, 
    const char* label) {
    return job_set((job_t*) malloc(sizeof(job_t)), pid, id, priority, label);
}

/* 
 * TODO: you must implement this function
 */
job_t* job_copy(job_t* src, job_t* dst) {
    
    if(src == NULL){
        return NULL;
    }
    
    if(strlen(src->label) != MAX_NAME_SIZE - 1){
        return NULL;
    }
    
    if(src == dst){
        return dst;
    }
    
    if(dst == NULL){
        pid_t pid = 0;
        unsigned int id = 0;
        unsigned int priority = 0;
        const char label [31];
        return job_copy(src, job_new(pid, id, priority, label));
    }
    
    if(dst != NULL && dst != src){
        job_set(dst, src->pid, src->id, src->priority, src->label);
        return dst;
    }
    
    return src;
}

/* 
 * TODO: you must implement this function
 */
void job_init(job_t* job) {
    
    if(job != NULL){
        job->pid = 0;
        job->id = 0;
        job->priority = 0;
        snprintf(job->label, MAX_NAME_SIZE, PAD_STRING);
    }
}

/* 
 * TODO: you must implement this function
 */
bool job_is_equal(job_t* j1, job_t* j2) {
    
    if(j1 == NULL){
        if(j2 == NULL){
            return true;
        } else {
            return false;
        }
    }
    
    if(j2 == NULL){
        if(j1 == NULL){
            return true;
        } else {
            return false;
        }
    }
    
    if(j1->pid == j2->pid && j1->id == j2->id && j1->priority == j2->priority && strcmp(j1->label,j2->label) == 0){
        return true;
    }
    
    return false;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - read the information in job.h about padding and truncation of job
 *      labels
 */
job_t* job_set(job_t* job, pid_t pid, unsigned int id, unsigned int priority,
    const char* label) {
        
     if(job == NULL){
         return job;
     }
     
     job_init(job);
     
     char newlabel[MAX_NAME_SIZE];
    
     job->pid = pid;
     job->id = id;
     job->priority = priority;
     
     if(label == NULL){
         snprintf(job->label, MAX_NAME_SIZE, PAD_STRING);
         
             
         } else {
             snprintf(newlabel, MAX_NAME_SIZE, "%s%s", label, PAD_STRING);
             snprintf(job->label, MAX_NAME_SIZE, newlabel);
         }
        
    return job;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - see malloc and calloc system library functions for dynamic allocation, 
 *      and the documentation in job.h for when to do dynamic allocation
 */
char* job_to_str(job_t* job, char* str) {
    
    if(job == NULL){
        return NULL;
    }
    
    if(strlen(job->label) != MAX_NAME_SIZE - 1){
        return NULL;
    }
    
    if(str == NULL){
        char* buffer = malloc(sizeof(str) * JOB_STR_SIZE);
        snprintf(buffer, JOB_STR_SIZE, JOB_STR_FMT, job->pid, job->id, job-> priority, job->label);
        
        if(buffer != NULL && strlen(buffer) == JOB_STR_SIZE - 1){
            return buffer;
        }
        
    } else {
        snprintf(str, JOB_STR_SIZE, JOB_STR_FMT, job->pid, job->id, job-> priority, job->label);
        if(strlen(str) == JOB_STR_SIZE - 1){
            return str;
        }
        
    }
    
    return NULL;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - see the hint for job_to_str
 */
job_t* str_to_job(char* str, job_t* job) {
    
    char label[30];
    pid_t pid = 0;
    unsigned int id = 0;
    unsigned int pri = 0;
    
    if(str == NULL || strlen(str) != JOB_STR_SIZE - 1){
        return NULL;
    }
    
    if(!(sscanf(str, JOB_STR_FMT, &pid, &id, &pri, label) == 4)){
        return NULL;
    }
    
    if(job != NULL){
        return job_set(job, pid, id, pri, label);
        
    } else {
        return job_new(pid, id, pri, label);
        
    }
    
    return NULL;
}

/* 
 * TODO: you must implement this function
 * Hint:
 * - look at the allocation of a job in job_new
 */
void job_delete(job_t* job) {
    
    free(job);
    
    return;
}

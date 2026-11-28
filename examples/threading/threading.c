#include "threading.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#define THREAD_OPERATION_OK                 0u

void* threadfunc(void* thread_param)
{
    //use local pointer, thread_param can not be used directly because it needs a casting 
    thread_data* ps_localData = (thread_data*)(thread_param);
    
    //sleeps @param wait_to_obtain_ms number of milliseconds
    usleep(ps_localData->wait_to_obtain_ms * 1000);
    
    //then obtains the mutex in @param mutex
    if(pthread_mutex_lock(ps_localData->mutex) != THREAD_OPERATION_OK)
    {
      //ps_localData->thread_complete_success = false; already set
      return thread_param;
    }
    
    //then holds for @param wait_to_release_ms milliseconds
    usleep(ps_localData->wait_to_release_ms * 1000);
    
    //then releases.
    if(pthread_mutex_unlock(ps_localData->mutex) != THREAD_OPERATION_OK)
    {
      //ps_localData->thread_complete_success = false; already set
      return thread_param;
    }
    
    //all ok
    ps_localData->thread_complete_success = true;
    
    /*The thread started should return a pointer to the thread_data structure when it exits, 
    * which can be  used to free memory as well as to check thread_complete_success for successful 
    * exit.*/
    
    //thread_param has already been modified by means of ps_localData
    
    //this pointer to return value is stored internally by pthread librarie until 
    //someone make a pthread_join
    return thread_param;
}



bool start_thread_obtaining_mutex(pthread_t *thread, pthread_mutex_t *mutex,int wait_to_obtain_ms, int wait_to_release_ms)
{
    bool b_retVal = false;
    //allocate memory for thread_data 
    //This way each thread has its own copy of ps_data
    thread_data* ps_data = malloc(sizeof(thread_data));
    
    bool conditionOne   = (ps_data != NULL);
    bool conditionTwo   = (thread  != NULL);
    bool conditionThree = (mutex   != NULL);
    bool checkConditions = ((conditionOne && conditionTwo && conditionThree) == true);
    
    if(checkConditions)
    {
      //setup mutex and wait arguments
      ps_data->wait_to_obtain_ms  = wait_to_obtain_ms;
      ps_data->wait_to_release_ms = wait_to_release_ms;
      ps_data->thread_complete_success = false;
      ps_data->thread = thread;
      ps_data->mutex  = mutex;
      
      /* The start_thread_obtaining_mutex function should only start the thread and should not block
       * for the thread to complete.
       *
       * The start_thread_obtaining_mutex function should use dynamic memory allocation for thread_data
       * structure passed into the thread.  The number of threads active should be limited only by the
       * amount of available memory.*/
      if(pthread_create(thread, NULL, threadfunc, ((void*)(ps_data))) != THREAD_OPERATION_OK)
      {
        free(ps_data);
        b_retVal = false;
      }
      else
      {
        //thread created
        /* If a thread was started succesfully @param thread should be filled with the 
         * pthread_create thread ID coresponding to the thread which was started.*/
         
         //pthread library autotically saves ID into thread pointer
        b_retVal = true;
      }
    }
    
    return b_retVal;
}


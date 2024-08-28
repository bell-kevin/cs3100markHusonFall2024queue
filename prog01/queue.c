/*
Kevin Bell
Program - A queue
CS 3100
Dr. Mark Huson
File: queue.c
This code implements a singly-linked list-based queue with functions for 
creation, insertion, deletion, and memory management.
*/

// queue.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "queue.h"

// Function to create a new queue
queue *createq(void) {
    queue *newqueue = (queue *)malloc(sizeof(queue));
    if (newqueue == NULL) {
        printf("Error: Memory allocation failed for queue.\n");
        return NULL;
    }
    newqueue->head = NULL;
    newqueue->tail = NULL;
    return newqueue;
}

// Function to enqueue a person into the queue
bool enqueue(queue *q, person p) {
    if (q == NULL) {
        printf("enqueue: Non-existent queue\n");
        return false;
    }

    node *newnode = (node *)malloc(sizeof(node));
    if (newnode == NULL) {
        printf("Error: Memory allocation failed for new node.\n");
        return false;
    }
    newnode->value = p;
    newnode->next = NULL;

    if (q->tail == NULL) { // Queue is empty
        q->head = newnode;
    } else {
        q->tail->next = newnode;
    }
    q->tail = newnode;
    return true;
}

// Function to dequeue a person from the queue
person dequeue(queue *q) {
    person empty_person = {"", 0}; // Initialize return variable
    if (q == NULL) {
        printf("dequeue: Non-existent queue error\n");
        return empty_person;
    }
    if (q->head == NULL) {
        printf("dequeue: Empty queue\n");
        return empty_person;
    }

    person return_value = q->head->value;
    node *temp = q->head;

    if (q->head == q->tail) { // Only one element
        q->head = NULL;
        q->tail = NULL;
    } else {
        q->head = q->head->next;
    }
    free(temp);
    return return_value;
}

// Function to check if the queue is empty
bool isemptyqueue(queue *q) {
    if (q == NULL) {
        printf("isemptyqueue: Non-existent queue\n");
        return true;
    }
    return (q->head == NULL);
}

// Function to empty the queue
bool emptyq(queue *q) {
    if (q == NULL) {
        printf("emptyq: Non-existent queue\n");
        return false;
    }
    while (!isemptyqueue(q)) {
        dequeue(q);
    }
    return true;
}

// Function to free the queue
bool freeq(queue *q) {
    if (q == NULL) {
        return true; // NULL queue is considered freed
    }
    if (isemptyqueue(q)) {
        free(q);
        return true;
    }
    return false; // Queue is not empty, cannot free
}
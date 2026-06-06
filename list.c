/*
* Andrew Aarons
* 6/2/2026
* Looney List
*/
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include "list.h"

#define BASE_CAPACITY 10 // Starting size for the first node's array

// The Node Structure
typedef struct node {
    void **data;        // The array of generic pointers (the circular queue)
    int capacity;       // The maximum number of items this node can hold
    int count;          // The current number of items in this node
    int front;          // The index of the first item in the circular queue
    struct node *next;  // Pointer to the next node
    struct node *prev;  // Pointer to the previous node
} NODE;

// The List Structure
struct list {
    NODE *head;         // Pointer to the first node
    NODE *tail;         // Pointer to the last node
    int totalItems;     // Total number of items across all nodes
};

// Helper function to create a new node with a specified capacity
// Big O: O(1)
static NODE *createNode(int capacity) {
    // Allocate memory for a new node
    NODE *newNode = malloc(sizeof(NODE));
    assert(newNode != NULL);
    // Allocate memory for the node's data array
    newNode->data = malloc(sizeof(void *) * capacity);
    assert(newNode->data != NULL);
    // Initialize the node's items
    newNode->capacity = capacity;
    newNode->count = 0;
    newNode->front = 0;
    newNode->next = NULL;
    newNode->prev = NULL;
    
    return newNode; // Return the newly created node pointer
}

//Allocates memory for a new empty list
//Big O: O(1)
LIST *createList(void){
    LIST *lp = malloc(sizeof(struct list)); //allocate memory for the list structure
    //check if malloc succeeded
    assert(lp != NULL);
    // Initialize the list structure
    lp->head = NULL;
    lp->tail = NULL;
    lp->totalItems = 0;
    return lp;
}

//Goes through the list and frees all memory for all nodes
//Big O: O(n)
void destroyList(LIST *lp){
    assert(lp != NULL); // Ensure the list pointer is not NULL

    NODE *current = lp->head;
    while (current != NULL) { // Traverse through each node in the list
        NODE *nextNode = current->next; // Store the next node before freeing
        free(current->data); // Free the data array of the current node
        free(current); // Free the current node itself
        current = nextNode; // Move to the next node
    }
    free(lp); // Finally, free the list structure itself
}

//Returns the total number of items in the list
//Big O: O(1)
int numItems(LIST *lp){
    assert(lp != NULL); // Ensure the list pointer is not NULL
    return lp->totalItems; // Return the total number of items in the list
}

//Adds an item to the front of the list
//Big O: O(1) best case, O(n) worst case when resizing is needed
void addFirst(LIST *lp, void *item){
    assert(lp != NULL); // Ensure the list pointer is not NULL
    // If the list is empty, create a new node and set it as both head and tail
    if (lp->totalItems == 0) {
        NODE *newNode = createNode(BASE_CAPACITY);
        newNode->data[0] = item; // Add the item to the new node's data array
        newNode->count = 1; // Update the count of items in the node
        lp->head = newNode; // Set the new node as the head of the list
        lp->tail = newNode; // Set the new node as the tail of the list
    } else {
        // If the head node is full, we need to create a new node and link it at the front
        if (lp->head->count == lp->head->capacity) {
            NODE *newNode = createNode(lp->head->capacity * 2); // Create a new node with double capacity
            newNode->data[0] = item; // Add the item to the new node's data array
            newNode->count = 1; // Update the count of items in the new node
            newNode->next = lp->head; // Link the new node to the current head
            lp->head->prev = newNode; // Link the current head back to the new node
            lp->head = newNode; // Update the head pointer to point to the new node
        } else {
            // If there is space in the head node, we can simply add the item there
            int insertIdx = (lp->head->front - 1 + lp->head->capacity) % lp->head->capacity; // Calculate index for circular queue insertion at front
            lp->head->data[insertIdx] = item; // Insert the item at the calculated index
            lp->head->front = insertIdx; // Update the front index of the head node
            lp->head->count++; // Increment the count of items in the head node
        }
    }
    lp->totalItems++; // Increment total items in the list after adding an item
}

//Adds an item to the end of the list
//Big O: O(1) best case, O(n) worst case when resizing is needed
void addLast(LIST *lp, void *item){
    assert(lp != NULL); // Ensure the list pointer is not NULL
    // If the list is empty, create a new node and set it as both head and tail
    if (lp->totalItems == 0) {
        NODE *newNode = createNode(BASE_CAPACITY);
        newNode->data[0] = item; // Add the item to the new node's data array
        newNode->count = 1; // Update the count of items in the node
        lp->head = newNode; // Set the new node as the head of the list
        lp->tail = newNode; // Set the new node as the tail of the list
    } else {
        // If the tail node is full, we need to create a new node and link it at the end
        if (lp->tail->count == lp->tail->capacity) {
            NODE *newNode = createNode(lp->tail->capacity * 2); // Create a new node with double capacity
            newNode->data[0] = item; // Add the item to the new node's data array
            newNode->count = 1; // Update the count of items in the new node
            newNode->prev = lp->tail; // Link the new node back to the current tail
            lp->tail->next = newNode; // Link the current tail to the new node
            lp->tail = newNode; // Update the tail pointer to point to the new node
        } else {
            // If there is space in the tail node, we can simply add the item there
            int insertIdx = (lp->tail->front + lp->tail->count) % lp->tail->capacity; // Calculate index for circular queue insertion at rear
            lp->tail->data[insertIdx] = item; // Insert the item at the calculated index
            lp->tail->count++; // Increment the count of items in the tail node
        }
    }
    lp->totalItems++; // Increment total items in the list after adding an item
}

//Removes and returns the first item in the list
//Big O: O(1) best case, O(n) worst case when resizing is
void *removeFirst(LIST *lp){
    assert(lp != NULL); // Ensure the list pointer is not NULL
    if (lp->totalItems == 0) { // If the list is empty, return NULL
        return NULL;
    }
    void *removedItem = lp->head->data[lp->head->front]; // Get the item to be removed from the head node's circular queue
    lp->head->front = (lp->head->front + 1) % lp->head->capacity; // Update the front index of the head node
    lp->head->count--; // Decrement the count of items in the head node
    lp->totalItems--; // Decrement total items in the list after removing an item

    // If the head node is now empty, we need to remove it from the list
    if (lp->head->count == 0) {
        NODE *oldHead = lp->head; // Store the old head node pointer for freeing later
        lp->head = lp->head->next; // Update the head pointer to point to the next node
        if (lp->head != NULL) { // If there is a new head node, update its previous pointer
            lp->head->prev = NULL;
        } else { // If there are no more nodes, set tail to NULL as well
            lp->tail = NULL;
        }
        free(oldHead->data); // Free the data array of the old head node
        free(oldHead); // Free the old head node itself
    }
    return removedItem; // Return the removed item
}

//Removes and returns the last item in the list
//Big O: O(1) best case, O(n) worst case when resizing is needed
void *removeLast(LIST *lp){
    assert(lp != NULL); // Ensure the list pointer is not NULL
    if (lp->totalItems == 0) { // If the list is empty, return NULL
        return NULL;
    }
    // Calculate the index of the last item in the tail node's circular queue
    int lastIdx = (lp->tail->front + lp->tail->count - 1) % lp->tail->capacity;
    void *removedItem = lp->tail->data[lastIdx]; // Get the item to be removed from the tail node's circular queue
    lp->tail->count--; // Decrement the count of items in the tail node
    lp->totalItems--; // Decrement total items in the list after removing an item

    // If the tail node is now empty, we need to remove it from the list
    if (lp->tail->count == 0) {
        NODE *oldTail = lp->tail; // Store the old tail node pointer for freeing later
        lp->tail = lp->tail->prev; // Update the tail pointer to point to the previous node
        if (lp->tail != NULL) { // If there is a new tail node, update its next pointer
            lp->tail->next = NULL;
        } else { // If there are no more nodes, set head to NULL as well
            lp->head = NULL;
        }
        free(oldTail->data); // Free the data array of the old tail node
        free(oldTail); // Free the old tail node itself
    }
    return removedItem; // Return the removed item
}

//Returns the first item in the list without removing it
//Big O: O(1)
void *getFirst(LIST *lp){
    assert(lp != NULL); // Ensure the list pointer is not NULL
    if (lp->totalItems == 0) { // If the list is empty, return NULL
        return NULL;
    }
    return lp->head->data[lp->head->front]; // Return the first item in the head node's circular queue
}

// Returns the last item in the list without removing it
// Big O: O(1)
void *getLast(LIST *lp){
    assert(lp != NULL); // Ensure the list pointer is not NULL
    if (lp->totalItems == 0) { // If the list is empty, return NULL
        return NULL;
    }
    // Calculate the index of the last item in the tail node's circular queue
    int lastIdx = (lp->tail->front + lp->tail->count - 1) % lp->tail->capacity;
    return lp->tail->data[lastIdx]; // Return the last item in the tail node's circular queue
}

// Returns the item at the specified index in the list without removing it
// Big O: O(n) in the worst case
void *getItem(LIST *lp, int index){
    assert(lp != NULL); // Ensure the list pointer is not NULL
    if (index < 0 || index >= lp->totalItems) { // Check if the index is out of bounds
        return NULL; // Return NULL if the index is invalid
    }
    NODE *current = lp->head; // Start from the head node
    int currentIndex = 0; // Initialize a counter to track the current index in the list

    // Traverse through the nodes until we find the node that contains the item at the specified index
    while (current != NULL) {
        if (currentIndex + current->count > index) { // Check if the current node contains the item at the specified index
            int itemIdx = (current->front + (index - currentIndex)) % current->capacity; // Calculate the index of the item within the current node's circular queue
            return current->data[itemIdx]; // Return the item at the calculated index
        }
        currentIndex += current->count; // Move to the next node and update the current index counter
        current = current->next; // Move to the next node in the list
    }
    return NULL; // This line should never be reached if the input index is valid, but we return NULL just in case
}

void setItem(LIST *lp, int index, void *item) {
    assert(lp != NULL && index >= 0 && index < lp->totalItems);
    
    NODE *current = lp->head;
    
    // Traverse nodes using the same logic as getItem
    while (current != NULL) {
        if (index < current->count) {
            int targetIndex = (current->front + index) % current->capacity;
            current->data[targetIndex] = item;
            return;
        }
        index -= current->count;
        current = current->next;
    }
}
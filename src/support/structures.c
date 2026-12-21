#include "structures.h"
#include "parser.h"

// Linked List Implementation

// create a singly linked list
struct ListNode* create_singly_node(void* value) {
    struct ListNode* node = malloc(sizeof(struct ListNode));
    node->node_t = NODE_SINGLY;
    node->as.singly->data = value;
    node->as.singly->next = NULL;
    return node;
}

// create a doubly linked list
struct ListNode* create_doubly_node(void* value) {
    struct ListNode* node = malloc(sizeof(struct ListNode));
    node->node_t = NODE_DOUBLY;
    node->as.doubly->data = value;
    node->as.doubly->next = NULL;
    node->as.doubly->prev = NULL;
    return node;
}

// traverse a linked list to next (if exists)
struct ListNode* traverse_next_or_null(struct ListNode* node) {
    if (node == NULL)
        return NULL;
    switch (node->node_t) {
        case NODE_SINGLY:
            return (struct ListNode*) node->as.singly->next;
        case NODE_DOUBLY:
            return (struct ListNode*) node->as.doubly->next;
        default:
            return NULL;
    }
}

// traverse a linked lisnt to prev (if exists)
// WARN: forgetting previous and failing to delete will cause memory leak
struct ListNode* traverse_prev_or_null(struct ListNode* node) {
    if (node == NULL)
        return NULL;
    switch (node->node_t) {
        case NODE_DOUBLY:
            return (struct ListNode*) node->as.doubly->prev;
        default:
            return NULL;
    }
}

// attach a new next node to a given node
bool attach_next_or_not(struct ListNode* node, struct ListNode* next) {
    if (node == NULL)
        return false;
    switch (node->node_t) {
        case NODE_SINGLY:
            if (node->as.singly->next == next)
                return true;
            node->as.singly->next = (void*) next;
            attach_prev_or_not(next, node);
            return true;
        case NODE_DOUBLY:
            if (node->as.doubly->next == next)
                return true;
            node->as.doubly->next = (void*) next;
            attach_prev_or_not(next, node);
            return true;
        default:
            return false;
    }
}

// attach a new previous node to given node
// WARN: forgetting previous and failing to delete will cause memory leak
bool attach_prev_or_not(struct ListNode* node, struct ListNode* prev) {
    if (node == NULL)
        return false;
    switch (node->node_t) {
        case NODE_SINGLY:
            attach_next_or_not(prev, node);
            return false;
        case NODE_DOUBLY:
            if (node->as.doubly->prev == prev)
                return true;
            node->as.doubly->prev = (void*) prev;
            attach_next_or_not(prev, node);
            return true;
        default:
            return false;
    }
}

// detach next (if possible)
struct ListNode* detach_next_or_null(struct ListNode* node) {
    if (node == NULL)
        return NULL;
    struct ListNode* next;
    switch (node->node_t) {
        case NODE_SINGLY:
            next = node->as.singly->next;
            detach_prev_or_null(next);
            node->as.singly->next = NULL;
            return next;
        case NODE_DOUBLY:
            next = node->as.doubly->next;
            detach_prev_or_null(next);
            node->as.doubly->next = NULL;
            return next;
        default:
            return NULL;
    }
}

// detach previous (if possible)
// WARN: forgetting previous and failing to delete will cause memory leak
struct ListNode* detach_prev_or_null(struct ListNode* node) {
    if (node == NULL)
        return NULL;
    struct ListNode* prev;
    switch (node->node_t) {
        case NODE_DOUBLY:
            prev = node->as.doubly->prev;
            detach_next_or_null(prev);
            node->as.doubly->prev = NULL;
            return prev;
        default:
            return NULL;
    }
}

// delete given node
void delete_list_node(struct ListNode *node) {
    if (node != NULL)
        free(node);
}


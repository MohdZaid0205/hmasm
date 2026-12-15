#ifndef ASSEMBLER_STRUCTURES_H
#define ASSEMBLER_STRUCTURES_H

#include "pch.h"

// Singly Linked List
struct SinglyListNode {
    void* data;
    void* next;
};

// Doubly Linked List
struct DoublyListNode {
    void* data;
    void* next;
    void* prev;
};

typedef struct SinglyListNode SListNode;
typedef struct DoublyListNode DListNode;

struct ListNode {
    enum {
        NODE_SINGLY,
        NODE_DOUBLY,
    } node_t;
    union {
        SListNode* singly;
        DListNode* doubly;
    } as;
};

struct ListNode* create_singly_node(void* value);
struct ListNode* create_doubly_node(void* value);
struct ListNode* traverse_next_or_null(struct ListNode* node);
struct ListNode* traverse_prev_or_null(struct ListNode* node);
bool attach_next_or_not(struct ListNode* node, struct ListNode* next);
bool attach_prev_or_not(struct ListNode* node, struct ListNode* prev);
struct ListNode* detach_next_or_null(struct ListNode* node);
struct ListNode* detach_prev_or_null(struct ListNode* node);

#endif

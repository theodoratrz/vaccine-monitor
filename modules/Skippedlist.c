#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Skippedlist.h"
#include "Citizen.h"
#include "VirusData.h"

struct skip_list
{
    int currentLevel;  /* list's current max level                    */
    int size;          /* number of elements in the list              */
    SkipNode dummy;    /* sentinel head node                          */
};

struct skip_list_node
{
    int key;
    ptr value;
    int height;        /* height of this node (0-indexed)             */
    SkipNode *next;    /* forward pointer array, length = height+1    */
};

/* ── helpers ──────────────────────────────────────────────────────── */

static SkipNode skiplistCreateNode(int key, int height, void *value)
{
    SkipNode node = malloc(sizeof(*node));
    if (node == NULL) { perror("malloc"); exit(1); }
    node->key    = key;
    node->value  = value;
    node->height = height;
    node->next   = calloc((size_t)(height + 1), sizeof(SkipNode));
    if (node->next == NULL) { perror("calloc"); exit(1); }
    return node;
}

/* ── public API ───────────────────────────────────────────────────── */

SkipList skiplist_create(void)
{
    SkipList list = malloc(sizeof(struct skip_list));
    if (list == NULL) { perror("malloc"); exit(1); }
    list->dummy        = skiplistCreateNode(INT_MIN, MAX_LEVEL, NULL);
    list->currentLevel = 1;
    list->size         = 0;
    return list;
}

void skiplist_destroy(SkipList s)
{
    if (s == NULL)
        return;

    SkipNode node = s->dummy;
    while (node != NULL) {
        SkipNode next = node->next[0];
        if (node != s->dummy && node->value != NULL)
            delete_citizen(node->value);
        free(node->next);
        free(node);
        node = next;
    }
    free(s);
}

int skiplist_randomLevel(void)
{
    int level = 1;
    while ((float)rand() / RAND_MAX < PROBABILITY && level < MAX_LEVEL)
        level++;
    return level;
}

void skiplist_insert(SkipList list, int key, ptr val)
{
    SkipNode update[MAX_LEVEL + 1];
    SkipNode it = list->dummy;
    int lvl;

    for (int i = 0; i <= MAX_LEVEL; i++)
        update[i] = NULL;

    for (int i = list->currentLevel; i >= 0; i--) {
        while (it->next[i] != NULL && it->next[i]->key < key)
            it = it->next[i];
        update[i] = it;
    }
    it = it->next[0];

    if (it == NULL || it->key != key) {
        lvl = skiplist_randomLevel();
        if (lvl > list->currentLevel) {
            for (int i = list->currentLevel + 1; i <= lvl; i++)
                update[i] = list->dummy;
            list->currentLevel = lvl;
        }
        SkipNode newNode = skiplistCreateNode(key, lvl, val);
        for (int i = 0; i <= lvl; i++) {
            newNode->next[i]  = update[i]->next[i];
            update[i]->next[i] = newNode;
        }
        list->size++;
    }
}

void skiplist_remove(SkipList list, int key)
{
    SkipNode update[MAX_LEVEL + 1];
    SkipNode it = list->dummy;

    for (int i = 0; i <= MAX_LEVEL; i++)
        update[i] = NULL;

    for (int i = list->currentLevel; i >= 0; i--) {
        while (it->next[i] != NULL && it->next[i]->key < key)
            it = it->next[i];
        update[i] = it;
    }
    it = it->next[0];

    if (it != NULL && it->key == key) {
        for (int i = 0; i <= list->currentLevel; i++) {
            if (update[i]->next[i] != it)
                break;
            update[i]->next[i] = it->next[i]; /* was: update[i]->next[1] — BUG FIXED */
        }
        free(it->next);
        free(it);
        list->size--;
    }

    while (list->currentLevel > 0 &&
           list->dummy->next[list->currentLevel] == NULL)
        list->currentLevel--;
}

SkipNode skiplist_findNode(SkipList list, int key)
{
    if (list == NULL)
        return NULL;

    SkipNode node = list->dummy;
    for (int i = list->currentLevel; i >= 0; i--) {
        while (node->next[i] != NULL && node->next[i]->key < key)
            node = node->next[i];
    }
    node = node->next[0];
    if (node != NULL && node->key == key)
        return node;
    return NULL;
}

SkipNode skiplist_getHead(SkipList list)
{
    return list ? list->dummy : NULL;
}

int skiplist_getCurrentLevel(SkipList list)
{
    return list ? list->currentLevel : 0;
}

SkipNode skiplist_getNextNode(SkipList list, SkipNode node)
{
    (void)list; /* unused but kept for API consistency */
    return (node != NULL) ? node->next[0] : NULL;
}

ptr skiplist_getNodeValue(SkipList list, SkipNode node)
{
    (void)list;
    return (node != NULL) ? node->value : NULL;
}

SkipNode skiplist_getFirstNode(SkipList list)
{
    return (list != NULL) ? list->dummy->next[0] : NULL;
}

void skiplist_print(SkipList list)
{
    if (list == NULL)
        return;
    printf("LIST SIZE: %d\n", list->size);
    for (int i = 0; i <= list->currentLevel; i++) {
        SkipNode node = list->dummy->next[i];
        printf("Level %d: ", i);
        while (node != NULL) {
            print_citizen(node->value);
            node = node->next[i];
        }
        printf("\n");
    }
}

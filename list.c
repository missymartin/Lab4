// list/list.c
// 
// Implementation for linked list.
//
// <Author>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

list_t *list_alloc() { 
  list_t* mylist =  (list_t *) malloc(sizeof(list_t)); 
  if (mylist == NULL){return NULL;}
  mylist->head = NULL;
  return mylist;
}

void list_free(list_t *l) {}

void list_print(list_t *l) {
  node_t *current;
  current = l-> head;
  printf("My List: \n");
  while(current != NULL){
    printf("%d\n", current->value);
    current = current->next;
  };
}

char * listToString(list_t *l) {
  char* buf = (char *) malloc(sizeof(char) * 10024);
  char tbuf[20];

	node_t* curr = l->head;
  while (curr != NULL) {
    sprintf(tbuf, "%d->", curr->value);
    curr = curr->next;
    strcat(buf, tbuf);
  }
  strcat(buf, "NULL");
  return buf;
}

int list_length(list_t *l) { 
  int count = 0;
  node_t *current = l-> head;
  while(current != NULL){
    current = current->next;
    count++;
  }
  return ((l== NULL)? -1: count); }

//new
void list_add_to_back(list_t *l, elem value) {
  // node_t *cur_node = (node_t *) getNode(value);
  node_t*new_node = (node_t *) malloc(sizeof(node_t));
  new_node->value = value;
  new_node->next = NULL;
  node_t*curr = l->head;
  if (l->head ==NULL){
    l->head = new_node;
  }
  else{
    while (curr->next != NULL) {
    curr = curr->next;
  }
  }
  curr->next = new_node;

}

void list_add_to_front(list_t *l, elem value) {
     /* Insert to front */
    node_t *new_node = (node_t *) malloc(sizeof(node_t));
    node_t *head = l->head;
    if(new_node == NULL){return;}
    new_node->value = value;
    new_node->next = head;
    l->head = new_node;
}

node_t * getNode(elem value) {
  node_t *mynode;

  mynode = (node_t *) malloc(sizeof(node_t));
  mynode->value = value;
  mynode->next = NULL;

  return mynode;
}

void list_add_at_index(list_t *l, elem value, int index) {
  if(index <= 0){return;};
  if(index == 1){list_add_to_front(l, value); return;};
  node_t *current = l->head;
  node_t *prev = NULL;
  int pointer_index = 1;
  while (pointer_index <index){
    prev = current;
    current = current->next;
    pointer_index++;
    if(current == NULL){return;}
  }
  node_t *insertion = (node_t *) malloc(sizeof(node_t));
  if (insertion == NULL) return;
  insertion->value = value;
  insertion->next = current;
  prev->next = insertion;
  };


elem list_remove_from_back(list_t *l) { 
  if(l == NULL || l->head == NULL){return -1;};
  node_t *current = l->head;
  while(current->next != NULL){
    current = current->next;
  }
  node_t *node_remove = current;
  elem remove_value = node_remove->value;
  return remove_value; }

elem list_remove_from_front(list_t *l) {
  if(l == NULL || l->head == NULL){return -1;};
  node_t *node_remove = l->head;
  elem remove_value = node_remove->value;
  l->head = l->head->next;
  node_remove->next = NULL;
  return remove_value;
}

elem list_remove_at_index(list_t *l, int index) { 
  if(index <= 0){return;};
  if(index == 1){return list_remove_from_front(l);};
  node_t *current = l->head;
  node_t *prev = NULL;
  int pointer_index = 1;
  while (pointer_index <index){
    prev = current;
    current = current->next;
    pointer_index++;
    if(current == NULL){return -1;}
  }

  elem remove_value = current->value;
  prev->next = current->next;
  current->next = NULL;
  return remove_value;
  };



bool list_is_in(list_t *l, elem value) { 
  node_t *current = l->head;
  if(l == NULL){return false;}
  while (current->value != value){
    current = current->next;
    if(current == NULL){return false;};
  }
  return true; }

elem list_get_elem_at(list_t *l, int index) { 
  if(index <= 0){return -1;};
  node_t *current = l->head;
  int pointer_index = 1;
  while (pointer_index <index){
    current = current->next;
    pointer_index++;
    if(current == NULL){return -1;}
  }
  return current->value; }

int list_get_index_of(list_t *l, elem value) { 
  node_t *current = l->head;
  int index = 1;
  while(current->value != value){
    current = current->next;
    index++;
    if(current == NULL){return -1;}
  }
  return index; }


#include<stdio.h>
#include<stdlib.h>
#include"types.h"


int main(int argc, char** argv){


}

void heapify(node_heap* heap){
    u32 i = (heap->size - 2)/2;
    
    while(heap->size > 1){
        u32 lidx = 2*i + 1;
        u32 ridx = 2*i + 2;

        if(( ridx < heap->size ) && ( heap->data[ridx].f < heap->data[lidx].f ) && ( heap->data[ridx].f < heap->data[i].f )){

            node temp = heap->data[i];
            heap->data[i] = heap->data[ridx];
            heap->data[ridx] = temp;

        }else if( heap->data[lidx].f < heap->data[i].f ){

            node temp = heap->data[i];
            heap->data[i] = heap->data[lidx];
            heap->data[lidx] = temp;

        }else{
            break;
        }

        i--;
    }
}

void heap_push(node_heap* heap, node new_node){
    if(heap->size >= heap->capacity) die("no capacity");

    heap->data[heap->size++] = new_node;

    u32 i = heap->size - 1;

    // sift up:
    while (i > 0 && heap->data[(i-1)/2].f > heap->data[i].f){
        node temp = heap->data[(i-1)/2];
        heap->data[(i-1)/2] = heap->data[i];
        heap->data[i] = temp;
        i = (i-1)/2;
    }
}

node heap_pop(node_heap* heap){

    node top = heap->data[0]; 

    heap->data[0] = heap->data[--heap->size];

    // sift-down
    u32 i = 0;
    while (1) {
        u32 l = 2*i + 1;
        u32 r = 2*i + 2;
        u32 smallest = i;

        if (l < heap->size && heap->data[l].f < heap->data[smallest].f)
            smallest = l;

        if (r < heap->size && heap->data[r].f < heap->data[smallest].f)
            smallest = r;

        if (smallest == i)
            break;

        node temp = heap->data[i];
        heap->data[i] = heap->data[smallest];
        heap->data[smallest] = temp;

        i = smallest;
    }

    return top;
}

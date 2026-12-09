a = {1,2,3,4,5}
b = {6,7,8,9,0}

### sa => a = {2,1,3,4,5}
### sb => b = {7,6,8,9,0}
### ss => b = {7,6,8,9,0} && a = {2,1,3,4,5}

### pa => a = {6,1,2,3,4,5}
### pb => b = {1,6,7,8,9,0}

### ra => a = {2,3,4,5,1}
### rb => b = {7,8,9,0,6}
### rr => a = {2,3,4,5,1} && b = {7,8,9,0,6}

### rra => a = {5,1,2,3,4}
### rrb => b = {0,6,7,8,9}
### rrr => a = {5,1,2,3,4} && b = {0,6,7,8,9} 

```
push_swap/
├── include/
│   └── push_swap.h
├── src/
│   ├── stack/
│   │   ├── stack_init.c
│   │   ├── stack_utils.c
│   │   └── stack_free.c
│   ├── operations/
│   │   ├── push.c
│   │   ├── swap.c
│   │   └── rotate.c
│   └── algorithms/
│       ├── bubble_sort.c
│       ├── chunk_sort.c
│       └── radix_sort.c
└── Makefile
```
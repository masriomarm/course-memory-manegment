# `CH11-L10`

Sweep

Sweep is easy! Trace was probably the hardest part of the garbage collector.

Every object now has an is_marked field that we can use to determine if an object is reachable or not. All we need to do is iterate over all the objects in the VM and free any object that is not marked. Once it's freed, we can also remove it from our VM.

One more thing that's not obvious about sweep(): Any object that is marked (we don't want to free it right now) needs to be reset to is_marked = false. That way the next time the mark phase runs, if it's not marked again it will be freed in the next cycle.

Assignment

- [ ] Complete the sweep function.
    - [ ] Iterate over all of the VM's objects:
        - [ ] If the object is marked, reset is_marked = false and continue.
        - [ ] Otherwise, free the object and set the data at that position in the stack to NULL.
    - [ ] Call stack_remove_nulls to remove any NULL objects from the VM's objects stack.
- [ ] Complete the `vm_collect_garbage` function. This is it! This is the function that runs the GC.
    - [ ] Call mark.
    - [ ] Call trace.
    - [ ] Call sweep.

Hope you liked the course! Great work.

Hint

You can use the snek_object_free function to free the objects

# `CH11-L9`

Trace

Now that we've done the first (and simplest) part: marking, we can trace through all of our objects and determine which ones are connected to the roots. For example:

``` py
def get_list():
  a = 5
  return [a]

print(get_list())
```

If we run this code it will return a list with the integer a inside of it. Our current mark function will mark the list, but it won't mark the integer a. Which means that when we go to sweep the memory, we will mark the list, but not the integer a. We'd then free a while it's still being used, and the operating system could then fill that memory with something else... which would be very bad!
So we need to prevent this!

But we also have another problem:

``` py
def get_list():
    a = []
    a.append(a)
    return [5]

print(get_list())
```

In the above (very dumb) example, we create a list that references itself and then return a completely unrelated list.

If our trace function looks for any object that is referenced by any other object it will consider a alive because it has a reference (albeit, to itself in this case). In fact, a is unreachable because when get_list returns, a is no longer used anywhere.

Tracing solves these problems. To be clear, tracing is part of the "mark" phase of mark and sweep. It's where we mark all the objects referenced by our root objects.

Assignment

This is one of the larger assignments, take your time. You're almost done with the course!

- [ ] Complete the `trace_mark_object` function in `vm.c`.
    - [ ] If the object is NULL or already marked, return immediately without doing anything.
    - [ ] Otherwise, mark the object and push it onto the gray_objects stack.
- [ ] Complete the `trace_blacken_object` function in `vm.c`.
    - [ ] If the object is an `INTEGER`, `FLOAT` or `STRING` do nothing. These don't contain references to other objects.
    - [ ] If it's a `VECTOR3`, call `trace_mark_object` on the x, y, and z fields.
    - [ ] If it's an `ARRAY`, call `trace_mark_object` on each element.
- [ ] Complete the trace function in `vm.c`.
    - [ ] Create a new stack (`stack_new`) with a capacity of 8 called `gray_objects`. If the allocation fails, return.
    - [ ] Iterate over each of the objects in the VM: if the object is marked, push it onto the `gray_objects` stack.
    - [ ] While the `gray_objects` stack is not empty:
        - [ ] Pop an object off the `gray_objects` stack.
        - [ ] Call `trace_blacken_object` on the object.
    - [ ] Free the `gray_objects` stack (`stack_free`)

# `CH11-L8`

In some mark and sweep implementations you'll see different ways to mark "root objects" - the objects directly referenced by stack frames. However, in our simplistic VM it's a bit easier to find and mark all of the directly referenced objects. You'll see why when you write it in a moment.

Assignment

Complete the mark function in `vm.c`. It should set every object that's directly referenced by a stack frame to is_marked = true.

1. [ ] Iterate over each frame in the VM
2. [ ] Iterate over each references object in each frame
3. [ ] Mark the objects as is_marked = true

# `CH11-L7`

Mark and Sweep

We finally have enough machinery in place to start thinking about the "Mark and Sweep" part of our garbage collector.
The Algorithm

Mark and Sweep garbage collection was first described by John McCarthy in 1960, primarily for managing memory in `((lisp))`. It's a two-phase algorithm:

1. **Mark Phase**: Traverses the object graph, marking all reachable objects.
2. **Sweep Phase**: Scan memory, collecting all unmarked objects, which are considered garbage.

Note! We don't keep track of how many times a particular object is referenced, like we did with reference counting! Instead, we keep track of which objects are referenced in each stack frame and then traverse our container objects looking for any other referenced objects. That's what "traverse the object graph" means - a fancy way of saying "look for objects".
The Algorithm

Assignment

1. [ ] In snekobject.h add an `is_marked` boolean to our `snek_object_t` struct.
2. [ ] In sneknew.c ensure the `is_marked` field is set to false when we create a `_new_snek_object`.

# `CH11-L6`

Frame References

Consider this example of Sneklang scopes and stack frames:

``` py
msg1 = "This is in scope 1"
def outer_func():
    msg2 = "This is in scope 2"
    def inner_func():
        msg2 = "This is in scope 3"
        return
    return
```

In scope 2, we add msg2 to its referenced objects. Once again, this is a bit simplified from what you would do in a real, production-grade language, but the idea is the same.

Each stack frame needs to know about all of the objects that it references.

Assignment

Complete the frame_reference_object function in vm.c. It should push the object onto the stack of references for the current frame.

# `CH11-L5`

Free

Recall the `refcount_free` function that you wrote in the previous chapter. It should have looked something like this:

``` c
void refcount_free(snek_object_t *obj) {
  switch (obj->kind) {
    case INTEGER:
    case FLOAT:
      break;
    case STRING:
      free(obj->data.v_string);
      break;
    case VECTOR3: {
      snek_vector_t vec = obj->data.v_vector3;
      refcount_dec(vec.x);
      refcount_dec(vec.y);
      refcount_dec(vec.z);
      break;
    }
    case ARRAY: {
      snek_array_t *array = &obj->data.v_array;
      for (size_t i = 0; i < array->size; i++) {
        refcount_dec(array->elements[i]);
      }
      free(array->elements);
      break;
    }
  }
  free(obj);
}
```

Assignment

Let's rewrite our free-ing logic for mark-and-sweep. Because the virtual machine is the one tracking objects, all of the refcount_dec work can be removed! There's some very cool tricks coming up for mark-and-sweep to manage this, but for now you can just trust me that we'll correctly free any of the contained elements if they are no longer alive.

- [ ] In snekobject.c complete the `snek_object_free` function.
    - [ ] INTEGER, FLOAT, and STRING objects should all work the same as the refcount version (non container types).
    - [ ] `VECTOR3` doesn't need to do anything before freeing the object, because the mark-and-sweep will handle the contained objects.
    - [ ] ARRAY should free the elements array, but not the objects themselves because the mark-and-sweep will handle that.
- [ ] In vm.c complete the `vm_free` function.
    - [ ] Iterate over all the VM's frames and free them using frame_free.
    - [ ] Free the frames stack itself using stack_free.
    - [ ] Iterate over all the VM's objects and free them using snek_object_free.
    - [ ] Free the objects stack itself using stack_free.
    - [ ] Free the VM struct itself.

# `CH11-L4`

Tracking Objects

Our virtual machine needs to track every Snek object that gets created.

We are no longer going to track how many times an object is referenced, but instead check at garbage collection time if each object is still referenced at all. If it is, keep it. If not, free it.
Assignment

- [ ] In vm.c complete the `vm_track_object`, which adds an object to our `vm->objects` stack in a more type-safe way.
- [ ] In sneknew.c update the `_new_snek_object` function. Before returning the newly allocated object, it should ensure it's tracked by the VM.

# `CH11-L3`

Stack Frames

Think back to the warnings I gave you about working with void* data types. It's easy to push the wrong kinds of data onto our stack_t because, like Starbucks Wi-Fi, it will let anything in.

So, to prevent us from shooting ourselves in the foot, we will create some functions that are more type safe and make it much more difficult to do the wrong thing when interacting with our `vm_t`. Wrong things like:

``` c
// The C compiler won't stop us :'(
stack_push(vm->frames, (void *)7);
stack_push(vm->frames, (void *)"uh oh");
```

But we want to make it easier on ourselves to only push `frame_t *` types onto `vm->frames`, so we'll write some wrapper functions to help us out.

Assignment

Take a look at the frame_t type in `vm.h`. It's a simple struct that holds a stack_t of `snek_object_t *` pointers that represent the object references in the frame.

- [ ] Complete the `vm_frame_push` function in vm.c. It should stack_push a frame_t * onto the vm->frames stack.
- [ ] Complete the `vm_new_frame` function in vm.c. It should:
    - [ ] Allocate a new `frame_t` on the heap.
    - [ ] Initialize the frame's references with a stack_new of capacity 8.
    - [ ] Push the newly allocated frame onto the `vm->frames` stack.
    - [ ] Return the newly allocated frame.
- [ ] Complete the `frame_free` function in vm.c. It should:
    - [ ] Free the frame_t's references stack (we have a special function for this)
    - [ ] Free the frame_t struct.

# `CH11-L2`

Pros and Cons

To solve our cyclic reference issue (and to force you to implement another GC algorithm, HA!) we're going to implement a Mark and Sweep garbage collector.
Pros of MaS

- Can detect cycles, and thus prevent memory leaks in certain cases
- Less on-demand bookkeeping (Remember: all work done by the GC is "wasted" - it doesn't make your GPT-4 wrapper custom AI product run any faster)
- Reduces potential performance degradation in highly multithreaded programs (refcounting requires atomic updates for thread safety)

Cons of MaS

- More complex to implement (heh, you'll see)
- Can cause "stop-the-world" pauses when lots of objects exist and must be freed (resulting in poor performance)
- Higher memory overhead
- Less predictable performance

Assignment

We'll be using a vm_t struct which stands for Virtual Machine Type. This vm_t simulates what would normally be tracked if Sneklang were a fully functional interpreted language (it's not). This virtual machine is much simpler than a real one because all we care about is demonstrating the garbage collection aspects.

Open vm.h and take a look at the vm_t struct. The frames field holds a stack of frames, which are pushed and popped as we enter and exit new scopes. For example:

``` py
msg1 = "This is in scope 1"
def outer_func():
    msg2 = "This is in scope 2"
    def inner_func():
        msg3 = "This is in scope 3"
        return
    return
```

At each of the scope entrances (in this case function calls), a new stack frame is pushed onto the frames stack. When we exit a scope (a function returns), we pop the stack frame off the frames stack. Because we use void * to work with generics in C, you can't actually tell what the data type held by the stack_t is for each field. We'll write some wrapper functions later to help us make sure that we don't accidentally push the wrong kinds of data into our stacks (yay, C!).

The objects field is also a stack, but it holds snek_object_t pointers.

- [ ] In vm.c complete the vm_new function. It should:
    - [ ] allocate space for a vm_t struct on the heap
    - [ ] initialize the frames stack with a capacity of 8 and the objects stack with a capacity of 8 using the stack_new function
    - [ ] return the pointer to our new vm_t struct
- [ ] Complete the vm_free function. It should:
    - [ ] free the frames and objects stacks (remember, we wrote a special stack_free function for this)
    - [ ] free the vm_t struct itself

# `CH11-L1`

Handling Cycles

We built a simple reference counting garbage collector. It can handle:

    Simple types, like INT and FLOAT.
    Dynamically allocated types, like STRING.
    Static Container types, like VECTOR3.
    Dynamic Container types, like ARRAY.

However, there's one little problem with our implementation. Take a look at this code:

``` py
snek_object_t *first = new_snek_array(1);
snek_object_t *second = new_snek_array(1);
// refcounts: first = 1, second = 1
snek_array_set(first, 0, second);
// refcounts: first = 1, second = 2
refcount_dec(first);
// refcounts: first = 0, second = 1
refcount_dec(second);
// refcounts: first = 0, second = 0
// all free!
```

We create a first array, and shove the second array inside of it. Everything here works as expected. The trouble arises when we introduce a cycle: for example, first contains second but second also contains first...
Assignment

Run the code in its current state. Notice that the assertions fail. Even though we decremented both the first and second arrays' refcounts, neither were freed (refcount = 0).

Fix the assertions to pass by updating them to match the sad reality of our current implementation.
Assignment

Run the code in its current state. Notice that the assertions fail. Even though we decremented both the first and second arrays' refcounts, neither were freed (refcount = 0).

Fix the assertions to pass by updating them to match the sad reality of our current implementation.
Observe

The reason both refcounts are stuck at one after being decremented, is because when first has its refcount decremented it already had 2. So it only drops to 1, which does not trigger a "free" of the second array:

``` py
void refcount_dec(snek_object_t *obj) {
  if (obj == NULL) {
    return;
  }
  obj->refcount--;
  if (obj->refcount == 0) {
    // this doesn't happen when refcount is 1
    return refcount_free(obj);
  }
  return;
}
```

And because second still has 2 refcounts, it also only drops to 1, which fails to trigger a "free" of the first array.

In other words, we have a cycle, and our simple reference counting garbage collector can't handle it.
Observe

# `CH9-L9`

Add

If you're familiar with Python, you'll be familiar with how Python objects can have an __add__ method. It allows developers to specify custom logic for different types of objects. For example, adding two integers we want to behave like this:

``` python
3 + 5
# 8
```

But with an array, we probably want it to work like this:

``` python
[3] + [5]
# [3, 5]
```

Assignment

This is the final lesson on objects, and it's a big one. Take your time - you'll be using a lot of the functions that you wrote in past chapters to complete this one.

Complete the snek_add function. It accepts two pointers to snek_object_t objects ("a" and "b") and returns a pointer to a new snek_object_t object (the result of the sum):

- [x] If either input is NULL, return NULL.
- [x] If "a" is an integer:
    - [ ] If "b" is an integer, return a new_snek_integer with the sum of the two integers.
    - [ ] If "b" is a float, return a new_snek_float with the sum of the integer and float.
    - [ ] Anything else, invalid operation, return NULL.
- [x] If "a" is a float:
    - [ ] If "b" is an integer, return a new_snek_float with the sum of the float and integer.
    - [ ] If "b" is a float, return a new_snek_float with the sum of the two floats.
    - [ ] Anything else, invalid operation, return NULL.
- [x] If "a" is a string:
    - [ ] If "b" is not a string, invalid operation, return NULL.
    - [ ] Otherwise:
        - [ ] Calculate the length of the new string by combining the length of the two strings (properly handling the null terminator)
        - [ ] Allocate memory for a new temporary string using calloc
        - [ ] Use strcat to append the data from a and then b to the temporary string.
        - [ ] Create a new_snek_string and pass in the temporary string.
        - [ ] Free the memory for the temporary string and return the new string object.
- [ ] If "a" is a vector3:
    - [ ] If "b" is not a VECTOR3, invalid operation, return NULL.
    - [ ] Otherwise:
        - [ ] Create a new_snek_vector3.
        - [ ] Recursively call snek_add for each of the x, y, and z fields. For example, a vector [1,2,3]+[4,5,6] should result in a new vector [5,7,9].
        - [ ] Return the new vector struct.
- [ ] If "a" is an array:
    - [ ] If "b" is not an array, invalid operation, return NULL.
    - [ ] Otherwise:
        - [ ] Create a new_snek_array with the combined length of the two arrays.
        - [ ] Iterate over each index in "a" and use snek_array_set and snek_array_get to copy the values from "a" to the new array.
        - [ ] Do the same for "b".
        - [ ] Return the new array object.
- [ ] If "a" is none of the above, invalid operation, return NULL.

We won't implement subtract, multiply, or divide but each of these would follow the same pattern. This is how arithmetic operations work in Sneklang!

# `CH9-L8`

Length

Now that we have all sorts of Snek Objects (integers, floats, strings, arrays, etc.), we need a convenient way to get the length of any Snek Object. In Python (Sneklang's dreaded competitor) it's as easy as:

print(len(x))

As a Python dev, you don't have to know the value of x ahead of time because Python keeps track of it under-the-hood for you. We want the same capability in Sneklang.

Assignment

In snekobject.c, complete the snek_length function:

- [ ] If the input is NULL return -1 (which we've chosen to indicate failure).
- [ ] If the input is an integer, its size is always 1.
- [ ] If the input is a float, its size is always 1.
- [ ] If the input is a string, its size is the length of the string in bytes.
- [ ] If the input is a VECTOR3, its size is always 3.
- [ ] If the input is an array, its size is stored in the v_array.size field.
- [ ] If the input is none of the above, return -1.

# `CH9-L7`

Get and Set

We can make empty arrays! ...Which is pretty useless, but at least the bones are there. Let's make them useful by allowing us to store and retrieve values from the array.

- snek_array_set - Sets a value at a specific index in the array. (This is effectively array[3] = new_value in Python)
- snek_array_get - Gets a value at a specific index in the array. (This is effectively print(array[7]) in Python)

Assignment

- [ ] Complete the snek_array_set function:
    - [x] If the object or the new value are NULL, return false.
    - [x] If the object's kind is not ARRAY, return false.
    - [x] If the index is out of bounds, return false. Remember, the v_array field has a size field.
    - [x] Set the value in the elements array at the specified index to the new value.
    - [x] Return true. The return value is a boolean that indicates success.
- [ ] Complete the snek_array_get function:
    - [x] If the object is NULL, return NULL.
    - [x] If the object's kind is not ARRAY, return NULL.
    - [x] If the index is out of bounds, return NULL.
    - [x] Return the value in the elements array at the specified index.

# `CH9-L8`

Array

Let's add a dynamically sized array to Sneklang. We'll do it in two parts. First, we'll just create an empty array. In a later lesson, we'll make it useful.
Assignment

- [x] In snekobject.h:
    - [x] Add a new enum value to the snek_object_kind_t enum called ARRAY.
    - [x] Create a new struct called snek_array_t that has two fields:
        - [x] size - the number of elements in the array, a size_t
        - [x] elements - a pointer to an array of snek object pointers, a snek_object_t **
    - [x] Add a new snek_array_t field (the struct type you just created) to snek_object_data_t called v_array.
    - [x] Declare the new_snek_array function.
- [x] In snekobject.c, complete the new_snek_array function. It should:
    - [ ] Accept a size parameter.
    - [x] Allocate memory for a new pointer to a snek_object_t, and if the allocation fails return NULL.
    - [x] Allocate memory for a new pointer to an array of snek objects (snek_object_t **).
        - [x] How much memory should you allocate? Think about it: probably the sizeof a pointer for each element in the array. We're not storing the actual snek objects in the array, just pointers to them.
        - [x] If the allocation fails, free the first snek object allocation and return NULL.
        - [x] Use calloc instead of malloc so there is no "junk" in our array to start, we want beautiful, pristine NULLs. Note that calloc takes two arguments: number of objects and the size of each object.
    - [x] Set the kind field to the appropriate enum.
    - [x] Create a new snek_array_t struct and set the size and elements fields.
    - [x] Set the v_array field of the new snek object to the newly created snek_array_t.
    - [x] Return the pointer to the new snek object.

# `CH1-L1`

Welcome to Memory Management

Understanding how your software runs on hardware is important for writing fast, performant code. In this course we'll be talking all about one of the main aspects of software performance: memory management.

Your browser does not support playing HTML5 video. You can instead. Here is a description of the content: Welcome To Memory Management

Goals of This Course

    Understand how and where programs store data in memory. Variables, functions and objects don't get to exist for free. Where do they live as your code runs?
    Learn how to make programs more efficient. Most performance related problems in backend software are memory related (at least in my experience). Learn how it all works so you can troubleshoot and optimize.
    Practice programming in a lower-level language. C gets you much closer to the hardware than Python, JavaScript, or Go. By writing C, you'll learn a lot about how software works closer to the metal.
    Learn about garbage collection (and build your own). You will likely work in a garbage collected language at some point, whether that's Python, Go, JavaScript or something else. Best to understand what trade-offs are being made.

This is not a C course. We will be writing C code, and we'll cover the basics of C that you'll need, but we're focusing on memory, not C.
Goals of This Course

    Understand how and where programs store data in memory. Variables, functions and objects don't get to exist for free. Where do they live as your code runs?
    Learn how to make programs more efficient. Most performance related problems in backend software are memory related (at least in my experience). Learn how it all works so you can troubleshoot and optimize.
    Practice programming in a lower-level language. C gets you much closer to the hardware than Python, JavaScript, or Go. By writing C, you'll learn a lot about how software works closer to the metal.
    Learn about garbage collection (and build your own). You will likely work in a garbage collected language at some point, whether that's Python, Go, JavaScript or something else. Best to understand what trade-offs are being made.

This is not a C course. We will be writing C code, and we'll cover the basics of C that you'll need, but we're focusing on memory, not C.
Prerequisites

    Coding experience: You should be comfortable writing code in at least one other language, like Python, JavaScript, or Go.
    CS Basics: We expect that you understand basic algorithms, data structures, OOP and FP concepts.

Prerequisites

    Coding experience: You should be comfortable writing code in at least one other language, like Python, JavaScript, or Go.
    CS Basics: We expect that you understand basic algorithms, data structures, OOP and FP concepts.

Building Sneklang

If you're familiar with super high-level languages, you're probably used to not thinking about memory. In this course, we'll be building the "Sneklang" programming language (okay just little parts of it) in C. We will study all about manually managing memory in C, and toward the end of the course, we'll build a simple garbage collector so that Sneklang devs don't have to think too hard.

A small bit of irony here is that C was originally considered a "high-level" language when it was released. And in fact, in some ways, it still is. Modern compilers & hardware are incredibly cool and make impressive optimizations. But even so, I think there is a lot we can learn together on our Sneklang journey 😃
Building Sneklang

If you're familiar with super high-level languages, you're probably used to not thinking about memory. In this course, we'll be building the "Sneklang" programming language (okay just little parts of it) in C. We will study all about manually managing memory in C, and toward the end of the course, we'll build a simple garbage collector so that Sneklang devs don't have to think too hard.

A small bit of irony here is that C was originally considered a "high-level" language when it was released. And in fact, in some ways, it still is. Modern compilers & hardware are incredibly cool and make impressive optimizations. But even so, I think there is a lot we can learn together on our Sneklang journey 😃
Assignment

The ultimate crime has been committed. Someone's confused "Python" with "Sneklang".

Update the code to print:

Starting the Sneklang interpreter...

Make sure to keep the \n newline character at the end of the print statement.
Assignment

The ultimate crime has been committed. Someone's confused "Python" with "Sneklang".

Update the code to print:

Starting the Sneklang interpreter...

Make sure to keep the \n newline character at the end of the print statement.
Assignment

The ultimate crime has been committed. Someone's confused "Python" with "Sneklang".

Update the code to print:

Starting the Sneklang interpreter...

Make sure to keep the \n newline character at the end of the print statement.


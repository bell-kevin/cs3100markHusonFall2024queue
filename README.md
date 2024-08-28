<a name="readme-top"></a>

![p](https://github.com/bell-kevin/cs3100markHusonFall2024queue/blob/main/Screenshots/Screenshot%20from%202024-08-28%2014-50-39.png)

# Program - A queue

THIS IS A LINUX ASSIGNMENT.

NOTE:  All assignments will include a banner indicating whether it is to be compiled within the Xv6 environment or a standard Linux environment.  The biggest difference is the libraries available and the syntax of some of the system calls.

 
Introduction:

While many of our assignments this semester will be done in the Xv6 operating system, this one will be accomplished in the normal Linux programming environment.  You may refer to the rubric below for information on how your program will be graded.

Before you begin, you might consider reading this tutorial

Links to an external site.. It has some useful tips for programming in the C environment.  In particular, pay attention to any material covering pointers.

20% of your grade requires valgrind on your system.  You will probably need to install it.  For any Debian based system, such as Linux Mint Debian Edition, Ubuntu, Mint, Majaro, MX, etc.  you will use the command:

sudo apt install valgrind

You may also need to change the permissions on the "runValgrind.sh" script file contained in the Program01.zip

Download Program01.zip file (the link is below), to add execute permissions. The Linux command is:

chmod +x runValgrind.sh

 
Purpose

This assignment Will cover basic C data structures and pointer manipulation.  It will prepare you for future assignments in this class where pointers will be used to access memory.  The amount of time you spend on this assignment will also be an indicator of the level of effort you may be spending on the programming assignments later in the course.  This assignment is designed to cover the following major topics:

    Structures
    C pointers
    Basic I/O
    Linked-lists

 
A singly-linked-list queue

A queue is a first-in-first-out data structure.  Conceptually, an element can be added to the queue (enqueue) at the back and removed from the queue (dequeue) at the front.  When implementing a queue, there are a few other functions that should be included. 

Each element of the queue will consist of a structure, called a node, defined with the following fields:

    A location to store our data
    A pointer to the next node in the queue

Our queue itself will only contain the pointers to the contents of the queue... An example of this concept is the line for tellers at a bank.  When the bank first opens, the queue has no one in it.  When customers arrive, they are always added to the end of the line and when they are waited on, they always come from the front of the line.

For our program we start with no queue, only a pointer that can point to the memory location for a queue.  The queue structure contains a head and  tail pointer for our queue.  When we allocate memory for a queue, we use the malloc function, which returns the address of that memory.  We must then initialize the values for the head and tail pointers, making them NULL to indicate our queue is empty.  This process is accomplished with a "createq" function, which takes no arguments and returns the address of the queue structure in memory.  We must save this to prepared location in our program (a pointer to the queue type).

New nodes are added to the back of the queue (at the tail pointer) using the "enqueue" function.  As people are served, we remove them from the front of the queue (the head) using the "dequeue" function. 

 
Implementation of a queue using a linked-list

When it comes to developing the C code to implement the data abstraction of a queue, there are many ways it can be done.  One way that we will be using later in the semester, is to store the values in the queue in an array and add and remove values from that array with the enqueue and dequeue commands, while using array indexes for the head and tail of the queue.  Another way, which is the way you will be implementing a queue in this assignment, is to employ a linked-list. 

A linked-list is a dynamic memory structure that grows and shrinks as values are added to it.  Rather than being stored in a contiguous block of memory, the values in the dynamic array are linked together with pointers.  Each element of a linked list is a structure that contains a value and a link to its neighbor.  The link is basically a pointer to another structure that contains a value and another pointer to another structure, and so on.  As an example, consider a linked-list representation of a queue as described above.  We have a main program variable that allows us to access the queue.  This variable receives its value when we create the queue using a malloc function.  As data is added to the queue, we add it at the tail pointer by making the node currently at the tail pointer point to the new node and then change the tail pointer as well.

This is a diagram indicating a main program variable that is a pointer to the structure queue, and allocated heap memory for the queue with head and tail pointers. The nodes in the queue are linked together by their "next" fields.  

 

The first box labeled myqueue, is a pointer to the type queue, located in static memory which points to the queue structure in dynamic memory.  This structure contains pointers to the first and last nodes in the queue (the head and tail respectively).  The type for this structure is given by the queue type,

typedef struct queue {
    node *head;             // a pointer to the head of the queue
    node *tail;             // a pointer to the tail of the queue
} queue;                    // alias "queue"  for "struct queue

The pointers called head and tail, point to a structure of type node, which is just a node in the linked list, and this type is given by

typedef struct node {       // a node in our linked list
    person value;           // a person in the linked list
    struct node *next;      // A pointer to the next node
} node;                     // alias "node" for "struct node"

Where the value is just a type of your choosing.  In this assignment we will employ linked lists of a record structure with a name and age, so that the type definition for value  is given by

typedef struct person {     // the type is "struct person"  not person
    char name[40];          // C uses character arrays for strings
    int age;
} person;                   // This is the creation of an alias, "person" for "struct person"

The pointer in the last node in the list, at the tail, is drawn differently.

This is a diagram indicating that the value of a pointer field is NULL.  

This image indicates that this pointer is NULL, so it doesn't point to anything else.

 
The Assignment

Your job for this assignment is to use the above data structures and create the following public functions to manipulate the queue (which are declared in queue.h, which is provided in an attached zip file):

queue *createq(void);  
bool enqueue(queue *, person);
person dequeue(queue *);  
bool isemptyqueue(queue *);
bool emptyq(queue *);    
bool freeq(queue *);   

 
These functions are described as follows:

    createq: This function should return a pointer to a queue type allocated from the heap.  The head and tail pointers should be initialized to NULL.  On failure, the function should return a NULL pointer (which is the default if the malloc function fails) and print an error message.  To use the malloc function you should have something similar to:
             newqueue = (queue *) malloc(sizeof(queue));
    which will result in newqueue (a pointer to the type queue) having the address of the memory allocated.  Return this value to the main program.
    enqueue: This function should take as its arguments a pointer to a queue type and the value (a person type) that is to be added to the tail of the queue, and return a bool  (NOTE:  bool is defined in the standard library, stdbool.h, included in queue.h) indicating success or failure, do not rely on the C/C++ shortcut of returning an integer value.  When you add a value to the queue you should:

            Check to make sure the queue pointer points to something (i.e., it is not NULL), if it is NULL, print an error message and return a false
            Allocate space for newnode, a node type, in the heap, if the malloc function fails, print an error message and return a false
            Copy the person into the value field of the new node (you will need to include string.h in your queue.c file)
            If the queue is empty, set the head to point to the newnode otherwise, set the next filed of the node at the tail pointer to point to newnode
            Set the next  field of newnode to NULL
            Set the tail of the queue to point to newnode

    dequeue: This function should take as its argument a pointer to the queue and should return the value from the head of the queue.  It should then:

            Initialize a return variable to {"", 0}
            If the queue pointer is NULL
                print an error message
            Else if the queue is empty
                print an error message
            Else
                Copy the value of the node at the queue head into the return variable
                Set a temp pointer to the value of head
                If the head is pointing to the last element (i.e. equals the tail)
                    Set the head and tail to NULL
                Else
                    Set the head to the temp pointer node's next field
                Free the space associated with the temp
            return the return variable

    isemptyqeue: This function should take as its argument a pointer to a queue and returns a true if the queue is empty or if the function was sent a NULL pointer.  Otherwise, a value of false is returned..
            Check to make sure the queue pointer points to something (i.e., it is not NULL), if it is NULL, print an error message and return true
            Return the value of checking if the queue is empty (check the initial values)
    emptyq: This function should take as its argument a pointer to a queue and should free up the space associated with the nodes in the queue.  This function should only attempt to free nodes from an existing queue and should use the other functions you have created in this assignment.
            If the queue pointer is NULL, is NULL, print an error message and return false
            If the queue is not empty, empty the queue and return true
    freeq: This function takes as its argument a pointer to a queue in memory 
            If the queue pointer points is NULL, return true
            If the queue is empty, free the memory for the queue and return true
            Return false

 
Getting started

You should copy the accompanying zip file (Program01.zip

Download Program01.zip ) from Canvas. 

Your job is to create the file queue.c, which contains definitions of the functions defined in queue.h.  You should include the queue.h header file as well as stdlib.h, string.h, and stdio.h in your version of queue.c (see prog01.c for an example).  The functions you create will be used in the prog1.c  program which performs a few tests with your queue functions.  You should not alter the prog01.c or queue.h files, since  you will not be turning in those files as part of your assignment .

Your program will be tested for memory leak using valgrind.  A script is provided in the zip file.  To test your program you would type the following from the Linux command line:

./runValgrind.sh  ./prog01

 
Using the Makefile

The file Makefile  is a text file used as a compilation manager in Unix.  It compiles code that have been changed and links precompiled object files together to make executable programs for you.  You use the Makefile by typing “make” on the command prompt (in the same directory as the Makefile.)

The format for statements in a Makefile are given as

target: dependencies 
       command

Where the tabs (not spaces) before dependencies and command are very important! When you type “make” the Makefile causes the make command to execute the first target by default, “all" in this case. Since you requested the “all” target, the make program looks at its dependencies and sees that the files that is required to create it are main.o and queue.o.  The make program then looks to see if main.o is up to date by comparing its date time stamp to the date time stamp for the files listed as its dependencies in the Makefile, which is given by other targets and dependencies.

main.o: main.c
       gcc ­‐c main.c

This line says that the main.o object file depends on its source main.c.  If main.c  has been changed since the last compile, then main.o is created with the command (the "-c" flag tells the compiler to "compile only, do not link and create an executable"):

gcc ­‐c main.c

Once main.o and queue.o (in a similar manner) are created (and hence up to date), the command beneath target listing for "all" is executed.   In this case, the command is

gcc main.o queue.o –o Assignment1

So when you type, “make”, the program “Assignment1” is created by linking the object files main.o and queue.o.  The queue.o file is a pre-compiled object file, which contains the solution.  Your job is to write your own queue.c file that compiles to create your own queue.o. 

To run “Assignment1” run the following from the command prompt:

$./Assignment1

A series of tests will run. 

Then run your program with the runValgrind.sh bash script:

$./runValgrind.sh ./Assignment1

You can also clean up your directory by typing “make clean”, and this will remove all of the object files and the executable from the directory.

 
Deliverables and due date

You only need to submit your version of queue.c to Canvas by the due date.

This project must be done alone. Note that it is always OK to talk to others about your code, as well as help them debug their code. Copying code, however, is considered cheating. Don't do it! How will you learn that way? Include comments in the header section of your program that indicates who you spoke with and the general topic of the conversation.  Similar to a citation in a paper, this will prevent you from being accused of cheating should very similar methods, names, etc. be used in your programs.

The following is the zip file of "runValgrind.sh," "prog01.c," "queue.h," and "Makefile."  Program01.zip

Download Program01.zip 

Be aware that you can use any environment with a C complier to develop this project, but that the target machine is a Debian based Linux virtual machine. Visual Studio under Windows will leave artifacts that will prevent your program from working properly in the Linux environment.

 
Sample output (from my solution file): 

gcc -std=c18 -c prog01.c
gcc -std=c18 -c queue.c
gcc -std=c18 -o prog01 prog01.o queue.o
Test 001: isemptyqueue with NULL pointer                  --- passed

Test 002: enqueue      with NULL pointer.                 enqueue: Non-existent queue
--- passed

Test 002: dequeue      with NULL pointer.                 dequeue: Non-existent queue error
--- passed

Test 003: createq      create new queue                   --- passed

Test 004: dequeue      empty queue returns empty struct   dequeue: Empty queue, invalid return value
--- passed

Test 005: freeq        with NULL pointer.                 --- passed

Test 006: freeq        with empty queue.                  --- passed


Test 007: createq      create queue - 0                   --- passed


Test 008: createq      create queue - 1                   --- passed


Test 009: createq      create queue - 2                   --- passed

Test 010: enqueue      Add Albus Dumbledore     - queue 0 --- passed 

Test 011: enqueue      Add Harry Potter         - queue 0 --- passed 

Test 012: enqueue      Add Ronald Weasley       - queue 0 --- passed 

Test 013: dequeue      dequeue     Albus Dumbledore       --- passed

Test 014: isemptyqueue with non-empty queue               --- passed

Test 015: enqueue      Add James Tiberius Kirk  - queue 1 --- passed

Test 016: enqueue      Add Spock                - queue 1 --- passed

Test 017: enqueue      Add John Sheridan        - queue 2 --- passed

Test 018: enqueue      Add Delen                - queue 2 --- passed

Test 019: freeq        with non-empty queue               --- passed

Test 020: dequeue      dequeue Harry Potter               --- passed

Test 021: dequeue      dequeue Ronald Weasley             --- passed

Test 022:: freeq       queue 0, an empty queue            --- passed

Test 024: emptyq -     queue 1                            --- passed

Test 025: freeq -      queue 1                            --- passed

Test 026: emptyq -     queue 2                            --- passed

Test 027: freeq -      queue 2                            --- passed

************** Testing complete. *******************
Total number of tests failed: 0

==9462== Memcheck, a memory error detector
==9462== Copyright (C) 2002-2022, and GNU GPL'd, by Julian Seward et al.
==9462== Using Valgrind-3.19.0 and LibVEX; rerun with -h for copyright info
==9462== Command: ./prog01
==9462== 
Test 001: isemptyqueue with NULL pointer                  --- passed

Test 002: enqueue      with NULL pointer.                 enqueue: Non-existent queue
--- passed

Test 002: dequeue      with NULL pointer.                 dequeue: Non-existent queue error
--- passed

Test 003: createq      create new queue                   --- passed

Test 004: dequeue      empty queue returns empty struct   dequeue: Empty queue, invalid return value
--- passed

Test 005: freeq        with NULL pointer.                 --- passed

Test 006: freeq        with empty queue.                  --- passed


Test 007: createq      create queue - 0                   --- passed


Test 008: createq      create queue - 1                   --- passed


Test 009: createq      create queue - 2                   --- passed

Test 010: enqueue      Add Albus Dumbledore     - queue 0 --- passed 

Test 011: enqueue      Add Harry Potter         - queue 0 --- passed 

Test 012: enqueue      Add Ronald Weasley       - queue 0 --- passed 

Test 013: dequeue      dequeue     Albus Dumbledore       --- passed

Test 014: isemptyqueue with non-empty queue               --- passed

Test 015: enqueue      Add James Tiberius Kirk  - queue 1 --- passed

Test 016: enqueue      Add Spock                - queue 1 --- passed

Test 017: enqueue      Add John Sheridan        - queue 2 --- passed

Test 018: enqueue      Add Delen                - queue 2 --- passed

Test 019: freeq        with non-empty queue               --- passed

Test 020: dequeue      dequeue Harry Potter               --- passed

Test 021: dequeue      dequeue Ronald Weasley             --- passed

Test 022:: freeq       queue 0, an empty queue            --- passed

Test 024: emptyq -     queue 1                            --- passed

Test 025: freeq -      queue 1                            --- passed

Test 026: emptyq -     queue 2                            --- passed

Test 027: freeq -      queue 2                            --- passed

************** Testing complete. *******************
Total number of tests failed: 0

==9462== 
==9462== FILE DESCRIPTORS: 3 open (3 std) at exit.
==9462== 
==9462== HEAP SUMMARY:
==9462==     in use at exit: 0 bytes in 0 blocks
==9462==   total heap usage: 12 allocs, 12 frees, 1,480 bytes allocated
==9462== 
==9462== All heap blocks were freed -- no leaks are possible
==9462== 
==9462== For lists of detected and suppressed errors, rerun with: -s
==9462== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)


The important thing you are looking for is the amount of HEAP in use at the end of your program.

 
CS3100 - Queue		
CS3100 - Queue
Criteria	Ratings	Pts
Program compiles correctly when the grader types "make" from the command prompt
	
10 pts
Full Marks
7 pts
3 or fewer modifications required to compile program
0 pts
No Marks
	
/ 10 pts
Program does not crash (presuming that it runs)
	
10 pts
Full Marks
5 pts
Functions do NOT use each other so code is replicated, leading to potential errors
0 pts
No Marks
	
/ 10 pts
Queues are created
	
10 pts
Full Marks
0 pts
No Marks
	
/ 10 pts
Can enqueue correctly
	
10 pts
Full Marks
7 pts
Crash if given a non-existent stack
0 pts
No Marks
	
/ 10 pts
Can dequeue correctly, the correct value is returned
	
10 pts
Full Marks
7 pts
Dequeues correctly, but no error message when empty
6 pts
Crash if sent a non-existent queue
3 pts
Returns value but doesn't free node
0 pts
No Marks
	
/ 10 pts
the isemptyqueue function returns true or false correctly
	
10 pts
Full Marks
5 pts
Value returned is not from stdbool.h
0 pts
No Marks
	
/ 10 pts
freeq frees the memory of the stack
	
10 pts
Full Marks
7 pts
Crashes if given non-existent queue
5 pts
Frees a non-empty queue
0 pts
No Marks
	
/ 10 pts
emptyq deletes all the nodes in the stack correctly
	
10 pts
Full Marks
5 pts
Does not use isemptyqueue and dequeue to function
0 pts
No Marks
	
/ 10 pts
When valgrind is used then no memory leaks are detected
	
20 pts
Full Marks
0 pts
No Marks
	
/ 20 pts
Total Points: 0

--------------------------------------------------------------------------------------------------------------------------
== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

<p align="right">(<a href="#readme-top">back to top</a>)</p>

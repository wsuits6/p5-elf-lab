// P5 ELF LAB
// Objective: Build a program we can inspect with ELF tools (readelf, nm, objdump, strings)

// Include stdio.h for printf


// Declare a global string pointer named secret_message
// Type: const char *
// Initialize it to: "this string should be findable with strings"


// Declare a global counter named global_counter
// Type: int
// Initialize it to: 0


// ============================================================
// FUNCTION: log_event
// Purpose: Increment counter and print an event message
// Parameters: const char *event
// Return: void
// ============================================================

// Declare function log_event that takes a const char *event

    // Increment global_counter by 1
    
    
    // Print "Event #" followed by the counter value and the event string
    // Format: "Event #%d: %s\n"
    // Use global_counter for %d and event for %s
    

// Close log_event function


// ============================================================
// FUNCTION: main
// Purpose: Entry point - call log_event a couple times
// ============================================================

// Declare main function

    // Call log_event with the message "Program started"
    
    
    // Call log_event with secret_message
    
    
    // Return 0

// Close main function


// COMPILATION:
// gcc -g -O0 -o elf_lab project5_elf_lab.c
//
// INVESTIGATION COMMANDS:
//
// 1. File type identification:
//    file elf_lab
//
// 2. ELF header:
//    readelf -h elf_lab
//    Look for: Entry point, Type (DYN/EXEC), Machine (x86-64)
//
// 3. Section headers:
//    readelf -S elf_lab
//    Find: .text (code), .rodata (strings), .data (initialized globals), .bss (zero-init globals)
//
// 4. Symbols:
//    nm elf_lab
//    Find: main, log_event, global_counter, secret_message
//    Look for 'U' symbols (undefined - external references like printf)
//
// 5. Strings:
//    strings elf_lab | grep "findable"
//    This should show your secret_message
//
// 6. Disassembly:
//    objdump -d -M intel elf_lab
//    Find the log_event function
//    Look for the instructions that increment global_counter:
//      - Load value from memory (mov eax, DWORD PTR [rip+offset])
//      - Increment (add eax, 0x1)
//      - Store back (mov DWORD PTR [rip+offset], eax)
//
// QUESTIONS TO ANSWER:
// - Where is global_counter stored? (.data or .bss?)
// - Where is secret_message (the pointer variable) stored?
// - Where is the string literal "this string..." stored? (.rodata)
// - Where are the functions stored? (.text)
// - What does the 'U' next to printf mean? (Undefined - comes from libc)

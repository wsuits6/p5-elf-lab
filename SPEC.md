# P5 ELF LAB — IMPLEMENTATION SPECIFICATION

## OBJECTIVE
Build a small C program whose global variables, string data, function symbols and external library references can be investigated through ELF inspection tools.

---

## 01. HEADER REQUIREMENTS

Import the standard input/output functionality needed to display program messages.

Do not import unnecessary libraries.

**Required:**
- `stdio.h`

---

## 02. GLOBAL STRING POINTER

Declare:

```
Identifier: secret_message
Type: const char *
Storage duration: static storage duration
Initial value: "this string should be findable with strings"
```

**Understand:**
- Pointer declaration
- const-qualified character data
- String literals
- Global variables
- Relocations
- Read-only string storage

**Investigate the difference between:**
- The string literal's storage location
- The pointer variable's storage location

---

## 03. GLOBAL COUNTER

Declare:

```
Identifier: global_counter
Type: int
Initial value: 0
```

**Investigate:**
- Global variable storage
- Zero-initialized data
- The BSS section
- How ELF represents zero-initialized storage

---

## 04. EVENT LOGGING FUNCTION

Implement:

```
Function name: log_event
Return type: void
Parameter: const char *event
```

**IMPLEMENTATION SEQUENCE:**
1. Receive a pointer to an event string
2. Increment global_counter
3. Display an event identifier
4. Display the current counter value
5. Display the event string
6. Ensure the output uses the appropriate format specifiers

**FORMAT REQUIREMENTS:**
- Use `%d` for the int counter
- Use `%s` for the character string
- Include a newline in the output

**Understand why the event parameter is a pointer to constant character data.**

---

## 05. MAIN FUNCTION

Implement:

```
Function name: main
Return type: int
Parameters: none
```

**IMPLEMENTATION SEQUENCE:**
1. Call log_event with the startup message
2. Call log_event with secret_message
3. Return the successful program exit status

---

## 06. ELF FILE IDENTIFICATION

Compile the program with debug information and no optimization:
```bash
gcc -g -O0 -o elf_lab project5_elf_lab.c
```

Use the file utility:
```bash
file elf_lab
```

**Determine:**
- ELF class (32-bit or 64-bit)
- Architecture
- Endianness
- Whether the executable is PIE
- Whether the file is dynamically linked

---

## 07. ELF HEADER INSPECTION

Inspect the ELF header:
```bash
readelf -h elf_lab > analysis/p5.readelf-h.txt
```

**Record:**
- ELF type
- Entry point address
- Machine architecture
- ELF version
- Program header information
- Section header information

**Compare the entry point with the address of main.**

Explain why they are normally different.

---

## 08. ELF SECTION INVESTIGATION

Investigate sections:
```bash
readelf -S elf_lab > analysis/p5.readelf-S.txt
```

**Key sections to investigate:**
- `.text` - executable code
- `.rodata` - read-only data
- `.data` - initialized writable data
- `.bss` - zero-initialized data

**Determine where the following items are represented:**
- Function machine instructions
- String literal contents
- Initialized global data
- Zero-initialized global data

Do not assume every compiler/linker arrangement places all related objects in exactly the same named section.

**Inspect the actual binary.**

---

## 09. SYMBOL INVESTIGATION

Use nm to investigate:
```bash
nm elf_lab > analysis/p5.nm.txt
```

**Symbols to locate:**
- main
- log_event
- global_counter
- secret_message
- External symbols

**Identify:**
- Defined symbols
- Undefined symbols
- Symbol addresses
- Symbol types

**Explain the meaning of `U` in nm output.**

---

## 10. STRING INVESTIGATION

Use strings to locate the secret message:
```bash
strings elf_lab > analysis/p5.strings.txt
```

**Investigate:**
- String contents
- String file offsets (use `strings -t x`)
- Minimum string length
- Relationship between file offsets and section offsets

---

## 11. DISASSEMBLY

Disassemble the executable using Intel syntax:
```bash
objdump -d -M intel elf_lab > analysis/p5.objdump.txt
```

**Locate:**
- main function
- log_event function
- The global counter increment
- Calls to external functions (printf)
- The instructions responsible for displaying output

**Identify the instruction sequence that reads, increments and writes global_counter.**

Expected pattern:
```asm
mov    eax, DWORD PTR [rip+0x...]    # load global_counter
add    eax, 0x1                       # increment
mov    DWORD PTR [rip+0x...], eax    # store back
```

---

## 12. REQUIRED ANALYSIS FILES

Save the results in `analysis/`:

- `p5.readelf-h.txt` - ELF header
- `p5.readelf-S.txt` - Section headers
- `p5.readelf-l.txt` - Program headers
- `p5.nm.txt` - Symbol table
- `p5.strings.txt` - String dump
- `p5.objdump.txt` - Disassembly
- `p5_report.md` - Your analysis

---

## 13. ELF REPORT

Write a report in `analysis/p5_report.md` explaining:

1. **ELF file type**
   - ET_EXEC vs ET_DYN
   - What does DYN mean for executables?

2. **Entry point**
   - Where does execution begin?
   - Why isn't it main?
   - What is _start?

3. **ELF sections**
   - Where is executable code stored?
   - Where are string literals stored?
   - Where is global_counter stored?
   - What is the BSS section?

4. **Symbol table**
   - Which symbols are defined in this binary?
   - Which symbols are undefined?
   - What do the symbol type codes mean?

5. **Undefined symbols**
   - Why is printf undefined?
   - Where will it be resolved?
   - What is dynamic linking?

6. **External library references**
   - Which libraries does this program need?
   - How does the dynamic linker find them?

7. **Global variable storage**
   - Where is global_counter stored?
   - Where is secret_message (the pointer) stored?
   - Where is the string literal stored?

8. **String storage**
   - What section contains string literals?
   - Why are they in a separate section?
   - What does .rodata mean?

9. **Machine instructions used by log_event**
   - How does it increment global_counter?
   - How does it call printf?
   - What is the instruction sequence?

---

## INVESTIGATION TIPS

**To find where global_counter lives:**
```bash
nm elf_lab | grep global_counter
readelf -s elf_lab | grep global_counter
```

**To find which section an address belongs to:**
Compare the symbol address from `nm` with the section addresses from `readelf -S`.

**To examine the string literal storage:**
```bash
readelf -x .rodata elf_lab
```

**To trace the increment operation:**
Disassemble log_event and look for memory operations on global_counter's address.

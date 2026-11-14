# Linux Stack Semantics on Exceptions

## When Exception taken from CPL > 0

### Hardware
When an interrupt or exception is taken to Ring 0 (Kernel Mode in Linux) from a 
higher numeric privilege level (i.e Ring 3 or User Mode in Linux), Hardware 
performs a switch of both the segment selectors and the stack pointer. The 
stack switched to is retrieved from the TSS (Task Segment Selector) for the 
currently executing task. In linux, this would be ESP0 since the Kernel runs in 
ring 0. This is documented in the Intel Software Developer's Manual, 
Volume 3A 7.12.1

The Exception Frame is then pushed to this SP0 stack:
  
  [rsp+0x0] = RIP (faulting IP)
  [rsp+0x8] = CS 
  [rsp+0x10] = RFLAGS
  [rsp+0x18] = RSP
  [rsp+0x20] = SS 
  
Or if the exception includes an Error Code:
  
  [rsp+0x0] = Error Code
  [rsp+0x8] = RIP (faulting IP)
  [rsp+0x10] = CS 
  [rsp+0x18] = RFLAGS
  [rsp+0x20] = RSP
  [rsp+0x28] = SS 

And control is transferred to the handler registered at the IDT entry
### Software (Linux)
The expansion of the macro idtentry_body used in entry stub generation for IDT
entries (defined in entry_64.S) expands to a call to error_entry. Error entry 
pushes registers to create the pt_regs structure,
checks the value of CS in the pushed pt_regs (still on SP0), and when 
CS indicates usermode, control will fall through to a jump to sync_regs 
(defined in traps.c). sync_regs performs the copy of the pt_regs from SP0 to 
the taks's kernel stack (current_top_of_stack) and returns the pointer to the 
newly-copied structure. Return from sync_regs lands back at the original call 
to error_entry in the idtentry_body, where RSP is updated to the task's kernel 
stack. Here the C code for the handler is called and executed on the task's 
kernel stack, SP0 is simply a trampoline stack and is not used further. 

## When Exception taken from CPL = 0
### Hardware
With no change in CPL, there is no hardware modification of segment registers 
or stack pointer. Hardware assumes the current stack in CPL0 is safe to use 
for exception handling. The frame pushed to the stack is the same as above. 
In legacy modes, the size of the frame pushed depending on whether CPL changed, 
however in 64-bit mode, aside from error codes, the registers shown above are
pushed unconditionally to ensure a consistent exception frame size for all 
interrupts. (Intel Software Developer's Manual Volume 3A 7.14.2)

And control is transferred to the handler registered at the IDT entry
### Software (Linux)
The expansion of the macro idtentry_body used in entry stub generation for IDT
entries (defined in entry_64.S) expands to a call to error_entry. Error entry 
pushes registers to create the pt_regs struct and checks the value of CS in the 
pushed structure. CS indicating kernelmode will cause a jump to 
error_kernelspace (bypassing the jump to sync_regs since we do not need to copy 
pt_regs to a new stack). error_kernelspace determines returns the pointer to 
pt_regs in RAX, and returns to the callsite of error_entry in the idtentry_body.
From this point on the paths for CPL=0 and CPL > 0 are the same until its time 
to exit. 






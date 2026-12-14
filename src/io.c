#include "../include/io.h"
#include "../include/state.h"
#include <stdio.h>

/*void step(core *cr, MEM *mem)
*{
*    if (check_fault(cr, mem, FAULT_PC_OUT_OF_BOUNDS))
*    {
*        fault(state, FAULT_PC_OUT_OF_BOUNDS);
*        return;
*    }
* 
*    if (check_break(cr))
*    {
*        printf("stopped at breakpoint 0x%04X\n", state->pc);
*        return;
*    }
* 
*    fetch_inst(&(cr.core[0]),&mem, &inst);
*    int exitcode = exec(&(cr.core[0]),&mem, &inst);
* 
*    // if (status == 0)
*    // {
*    //     printf("program halted\n");
*    // }
*    // else if (status == 2)
*    // {
*    //     fault(state,FAULT_INVALID_OPCODE);
*    // }
*    return;
*}
*/

void cont(core *cr, MEM *mem, int skip_count)
{
    int hit_count = 0;

    while (1)
    {
        if (check_fault(cr, mem, FAULT_PC_OUT_OF_BOUNDS)) return; 

        if (check_break(cr))
        {
            if (hit_count < skip_count)
            {
                hit_count++;

                int status = exec(state);

                if (status == 0)
                {
                    printf("program halted\n");
                    return;
                }

                if (status == 2)
                {
                    fault(state, FAULT_INVALID_OPCODE);
                    return;
                }

                continue;
            }

            printf("hit breakpoint at 0x%04X\n", state->pc);
            return;
        }

        int status = exec(state);

        if (status == 0)
        {
            printf("program halted\n");
            return;
        }

        if (status == 2)
        {
            fault(state, FAULT_INVALID_OPCODE);
            return;
        }
    }
    return;
}

void run(core *cr, MEM *mem)
{
    cont(cr,mem,0);
}

void mem(core *cr, MEM *mem,uint16_t start, uint16_t len)
{
    for (uint16_t i = 0; i < len; i++)
    {   
        if (start + i > 65535)
        {   
            printf("cant access memory beyond limit");
            return;
        }

        if (i % 4 == 0)
            printf("\n%04X: ", start + i);

        print_byte(mem, start+i);
    }

    printf("\n");
}

void regs(core *cr, MEM *mem)
{
    for (int i = 0; i < 8; i++)
        printf("R%d: %08X\n", i, cr->x[i]);

    printf("PC: %04X\n", state->pc);
    printf("SP: %04X\n", state->sp);

    printf("ZF: %u\n", state->zf);
    printf("SF: %u\n", state->sf);
}

void set_break(core *cr, MEM *mem, uint16_t addr)
{
    if (addr % 4 != 0)
    {
        printf("breakpoints must be 4-byte aligned\n");
        return;
    }

    if (addr >= state->file_size)
    {
        printf("breakpoint outside program\n");
        return;
    }

    if (state->breakpoint_map[addr])
    {
        printf("breakpoint already exists at 0x%04X\n", addr);
        return;
    }

    state->breakpoint_map[addr] = 1;

    printf("breakpoint set at 0x%04X\n", addr);
}

void unbreak(core *cr, MEM *mem, uint16_t addr)
{
    if (state->breakpoint_map[addr])
    {   
        state->breakpoint_map[addr] = 0;
        printf("breakpoint removed from 0x%04X\n", addr);
        return;
    }

    printf("no breakpoint at 0x%04X\n", addr);
}

void load(core *cr, MEM *mem, const char *filename)
{
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        printf("failed to open '%s'\n", filename);
        return;
    }

    if (fseek(fp, 0, SEEK_END) != 0)
    {
        printf("fseek failed\n");
        fclose(fp);
        return;
    }

    long file_size = ftell(fp);

    if (file_size < 0)
    {
        printf("ftell failed\n");
        fclose(fp);
        return;
    }

    rewind(fp);

    if (file_size == 0)
    {
        printf("empty file\n");
        fclose(fp);
        return;
    }

    if (file_size % 4 != 0)
    {
        printf("file size must be multiple of 4 bytes\n");
        fclose(fp);
        return;
    }

    if (file_size > 65536)
    {
        printf("program too large for RAM\n");
        fclose(fp);
        return;
    }

    // loading file, only if no errors

    init_state(state);
    state->file_size = file_size;
    state->sp = state->file_size;
    size_t bytes_read = fread(state->memory, 1, file_size, fp);
    fclose(fp);

    if (bytes_read != (size_t)file_size)
    {
        printf("failed to read entire file\n");
        return;
    }

    printf("loaded %ld bytes (%ld instructions)\n",
           file_size,
           file_size / 4);
}

void emulate(core *cr, MEM *mem, const char *filename)
{
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        printf("failed to open '%s'\n", filename);
        return;
    }

    if (fseek(fp, 0, SEEK_END) != 0)
    {
        printf("fseek failed\n");
        fclose(fp);
        return;
    }

    long file_size = ftell(fp);

    if (file_size < 0)
    {
        printf("ftell failed\n");
        fclose(fp);
        return;
    }

    rewind(fp);

    if (file_size == 0)
    {
        printf("empty file\n");
        fclose(fp);
        return;
    }

    if (file_size % 4 != 0)
    {
        printf("file size must be multiple of 4 bytes\n");
        fclose(fp);
        return;
    }

    if (file_size > 65536)
    {
        printf("program too large for RAM\n");
        fclose(fp);
        return;
    }

    // loading file, only if no errors

    init_state(state);
    state->file_size = file_size;
    state->sp = state->file_size;
    size_t bytes_read = fread(state->memory, 1, file_size, fp);
    fclose(fp);

    if (bytes_read != (size_t)file_size)
    {
        printf("failed to read entire file\n");
        return;
    }

    printf("loaded %ld bytes (%ld instructions)\n",
           file_size,
           file_size / 4);
}


int parse_io(core *cr, MEM *mem)
{
    printf("debugger> ");
    fflush(stdout);
    char line[MAX_LINE];
    if (fgets(line, sizeof(line), stdin) == NULL)
    {
        printf("io error, no input read\n");
        return 0;
    }
    line[strcspn(line, "\n")] = '\0';
    if (strncmp(line, "load ", 5) == 0)
    {
        load(state,line + 5);
    }
    else if (strcmp(line, "run") == 0)
    {
        run(state);
    }
    else if (strcmp(line, "step") == 0)
    {
        step(state);
    }
    else if (strncmp(line, "cont", 4) == 0)
    {
        int skip_count = 0;
    
        if (sscanf(line, "cont %d", &skip_count) != 1)
            skip_count = 0;
    
        cont(state, skip_count);
    }
    else if (strncmp(line, "break ", 6) == 0)
    {
        uint16_t addr;
        if (sscanf(line + 6, "%x", &addr) == 1)
            break(state,addr);
        else
            printf("invalid address\n");
    }
    else if (strncmp(line, "unbreak ", 8) == 0)
    {
        uint16_t addr;
        if (sscanf(line + 8, "%x", &addr) == 1)
            unbreak(state,addr);
        else
            printf("invalid address\n");
    }
    else if (strcmp(line, "regs") == 0)
    {
        regs(state);
    }
    else if (strncmp(line, "mem ", 4) == 0)
    {
        uint16_t start, len;
        if (sscanf(line + 4, "%u %u", &start, &len) == 2)
            mem(state,start, len);
        else
            printf("usage: mem <start> <len>\n");
    }
    else if (strcmp(line, "quit") == 0)
    {
        printf("quiting\n");
        return 0;
    }
    else
    {
        printf("unknown command\n");
    }
}

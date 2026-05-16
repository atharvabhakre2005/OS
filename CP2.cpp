#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

char M[300][4], IR[4], GR[4];
int C;
int PTR;
int job = 0;

struct PCB
{
    char job[4], TTL[4], TLL[4];
} pcb;

int VA, RA, TTC, LLC, TTL, TLL, EM, SI, TI, PI, ttl, tll, l = -1, IC, pte, InValid = 0;
int random_filled[30];
FILE *fin, *fout;
char line[41];

void initialization();
void load();
void Pagetable();
void allocate();
void startExecution();
void executeProgram();
void AddMap();
void Examine();
void MOS();
void Terminate();
void readData();
void writeData();

void initialization()
{
    printf("Starting job No.: %d\n\n", ++job);
    SI = TI = PI = TTC = LLC = TTL = TLL = EM = VA = RA = IC = PTR = InValid = 0;
    memset(random_filled, 0, sizeof(random_filled));
    memset(IR, '&', sizeof(IR));
    memset(GR, '_', sizeof(GR));
    for (int i = 0; i < 300; i++)
    {
        memset(M[i], '_', sizeof(M[i]));
    }
}

void load()
{
    while (fgets(line, sizeof(line), fin))
    {
        if (strncmp(line, "$AMJ", 4) == 0)
        {
            initialization();

            // Manually fill Job ID
            pcb.job[0] = line[4];
            pcb.job[1] = line[5];
            pcb.job[2] = line[6];
            pcb.job[3] = line[7];
            pcb.job[4] = '\0';

            // Manually convert TTL from characters to int
            ttl = (line[8] - '0') * 1000 + (line[9] - '0') * 100 +
                  (line[10] - '0') * 10 + (line[11] - '0');

            // Manually convert TLL from characters to int
            tll = (line[12] - '0') * 1000 + (line[13] - '0') * 100 +
                  (line[14] - '0') * 10 + (line[15] - '0');

            // Store TTL and TLL back to strings if needed
            sprintf(pcb.TTL, "%04d", ttl);
            sprintf(pcb.TLL, "%04d", tll);

            Pagetable();
            allocate();
        }
        else if (strncmp(line, "$DTA", 4) == 0)
        {
            startExecution();
        }
    }
}

void Pagetable()
{
    PTR = (rand() % 30) * 10;
    random_filled[PTR / 10] = 1;
    printf("PTR: %d\n", PTR);
    for (int i = PTR; i < PTR + 10; i++)
    {
        memset(M[i], '*', sizeof(M[i]));
    }
}

void allocate()
{
    int check = 0, pos = 0, k = 0;
    char str[3];
    while (!check)
    {
        pos = (rand() % 29) * 10;
        while (random_filled[pos / 10])
        {
            pos = (rand() % 29) * 10;
        }
        random_filled[pos / 10] = 1;
        snprintf(str, sizeof(str), "%d", pos);

        if (pos < 100)
        {
            M[PTR][2] = '0';
            M[PTR][3] = str[0];
        }
        else
        {
            M[PTR][2] = str[0];
            M[PTR][3] = str[1];
        }

        fgets(line, sizeof(line), fin);
        k = 0;
        for (int i = 0; i < strlen(line) / 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                M[pos + i][j] = line[k++];
                if (line[k] == 'H')
                {
                    check = 1;
                    M[pos + (i + 1)][0] = 'H';
                    M[pos + (i + 1)][1] = '0';
                    M[pos + (i + 1)][2] = '0';
                    M[pos + (i + 1)][3] = '0';
                }
            }
        }
    }
}

void startExecution()
{
    IC = 0;
    executeProgram();
}

void executeProgram()
{
    int no;
    char v[3];
    v[0] = M[PTR][2];
    v[1] = M[PTR][3];
    v[2] = '\0';
    no = atoi(v);

    while (IR[0] != 'H')
    {
        for (int k = 0; k < 4; k++)
        {
            IR[k] = M[(no * 10) + IC][k];
        }
        if (!isdigit(IR[2]) || !isdigit(IR[3]) || isalpha(IR[2]) || isalpha(IR[3]))
        {
            PI = 2;
            TI = (TTC >= ttl) ? 2 : 0;
            MOS();
        }

        VA = ((IR[2] - '0') * 10) + (IR[3] - '0');
        AddMap();
        Examine();
    }
}

void AddMap()
{
    int pos;
    pte = PTR + (VA / 10);
    if (M[pte][3] == '*')
    {
        PI = 3;
        printf("Valid Page Fault Handled\n");
        EM = 7;
        pos = (rand() % 29) * 10;
        while (random_filled[pos / 10])
        {
            pos = (rand() % 29) * 10;
        }
        random_filled[pos / 10] = 1;
        char str[3];
        snprintf(str, sizeof(str), "%d", pos);
        if (pos < 100)
        {
            M[pte][2] = '0';
            M[pte][3] = str[0];
        }
        else
        {
            M[pte][2] = str[0];
            M[pte][3] = str[1];
        }
    }
    else
    {
        printf("Invalid Page Fault\n");
        PI = 0;
    }
    int p = (M[pte][2] - '0') * 10 + (M[pte][3] - '0');
    RA = (p * 10) + (VA % 10);
    if (RA > 300)
    {
        PI = 2;
        TI = 0;
        MOS();
    }
}

void Examine()
{
    if (IR[0] == 'G' && IR[1] == 'D')
    {
        IC++;
        SI = 1;
        TTC += 2;
        TI = (TTC < ttl) ? 0 : 2;
        MOS();
    }
    else if (IR[0] == 'P' && IR[1] == 'D')
    {
        IC++;
        LLC++;
        TTC++;
        SI = 2;
        TI = (TTC < ttl) ? 0 : 2;
        MOS();
    }
    else if (IR[0] == 'L' && IR[1] == 'R')
    {
        IC++;
        if (PI == 3)
        {
            InValid = 1;
            TI = 0;
            MOS();
        }
        else
        {
            memcpy(GR, M[RA], 4);
            TTC++;
        }
        if (TTC > ttl)
        {
            PI = 3;
            TI = 2;
            MOS();
        }
    }
    else if (IR[0] == 'S' && IR[1] == 'R')
    {
        IC++;
        memcpy(M[RA], GR, 4);
        TTC += 2;
        if (TTC > ttl)
        {
            TI = 2;
            PI = 3;
            MOS();
        }
    }
    else if (IR[0] == 'C' && IR[1] == 'R')
    {
        IC++;
        if (PI == 3)
        {
            InValid = 1;
            TI = 0;
            MOS();
        }
        else
        {
            C = (memcmp(M[RA], GR, 4) == 0);
            TTC++;
        }
        if (TTC > ttl)
        {
            TI = 2;
            PI = 3;
            MOS();
        }
    }
    else if (IR[0] == 'B' && IR[1] == 'T')
    {
        IC++;
        if (PI == 3)
        {
            InValid = 1;
            TI = 0;
            MOS();
        }
        else
        {
            if (C)
                IC = VA;
            TTC++;
        }
        if (TTC > ttl)
        {
            TI = 2;
            PI = 3;
            MOS();
        }
    }
    else if (IR[0] == 'H')
    {
        IC++;
        TTC++;
        if (TTC > ttl)
        {
            TI = 2;
            PI = 3;
            MOS();
        }
        else
        {
            SI = 3;
            MOS();
        }
    }
    else
    {
        PI = 1;
        TI = (TTC > ttl) ? 2 : 0;
        MOS();
    }
}

void MOS()
{
    if (PI == 1)
    {
        if (TI == 0)
        {
            EM = 4;
            printf("Opcode Error\n");
            Terminate();
        }
        else if (TI == 2)
        {
            EM = 3;
            printf("Time Limit Exceeded\n");
            EM = 4;
            printf("Opcode Error\n");
            Terminate();
        }
    }
    else if (PI == 2)
    {
        if (TI == 0)
        {
            EM = 5;
            printf("Operand Error\n");
            Terminate();
        }
        else if (TI == 2)
        {
            EM = 3;
            printf("Time Limit Exceeded\n");
            EM = 5;
            printf("Operand Error\n");
            Terminate();
        }
    }
    else if (PI == 3)
    {
        if (TI == 0 && InValid == 1)
        {
            EM = 6;
            printf("Invalid Page Fault\n");
            Terminate();
        }
        else if (TI == 2)
        {
            EM = 3;
            printf("Time Limit Exceeded\n");
            Terminate();
        }
    }
    if (SI == 1)
    {
        if (TI == 0)
            readData();
        else if (TI == 2)
        {
            EM = 3;
            printf("Time Limit Exceeded\n");
            Terminate();
        }
    }
    if (SI == 2)
    {
        if (TI == 0)
            writeData();
        else if (TI == 2)
        {
            writeData();
            EM = 3;
            printf("Time Limit Exceeded\n");
            Terminate();
        }
    }
    if (SI == 3)
    {
        EM = 0;
        printf("No Error\n");
        Terminate();
    }
}

void Terminate()
{
    printf("\n\nMEMORY (After Execution):\n");
    for (int i = 0; i < 300; i++)
    {
        printf("M [%d] \t\t |", i);
        for (int j = 0; j < 4; j++)
        {
            printf("%c|", M[i][j]);
        }
        printf("\n");
    }
    printf("\nJob ID : %s \tTTL = %d\tTLL = %d\tTTC = %d\tLLC = %d\n", pcb.job, ttl, tll, TTC, LLC);
    printf("PTR = %d\tIC = %d\tEM = %d\tIR = %s\n", PTR, IC, EM, IR);

    fprintf(fout, "Job ID : %s \tTTL = %d\tTLL = %d\tTTC = %d\tLLC = %d\n", pcb.job, ttl, tll, TTC, LLC);
    fprintf(fout, "PTR = %d\tIC = %d\tEM = %d\tIR = %s\n", PTR, IC, EM, IR);

    if (EM == 0)
        fprintf(fout, "\nNo Errors\n");
    else if (EM == 1)
        fprintf(fout, "\nOut of Data\n");
    else if (EM == 2)
        fprintf(fout, "\nLine limit exceeded\n");
    else if (EM == 3)
        fprintf(fout, "\nTime Limit Exceeded\n");
    else if (EM == 4)
        fprintf(fout, "\nOpcode Error\n");
    else if (EM == 5)
        fprintf(fout, "\nOperand Error\n");
    else if (EM == 6)
        fprintf(fout, "\nInvalid Page Fault\n");

    printf("\nEnding of job No.: %d\n\n", job);
    fprintf(fout, "-----------------------------------------------------------------------------------\n");
    load();
    exit(0);
}

void readData()
{
    if (!fgets(line, sizeof(line), fin))
    {
        EM = 1;
        printf("Out of Data\n");
        Terminate();
    }
    if (strncmp(line, "$END", 4) == 0)
    {
        EM = 1;
        printf("Out of Data\n");
        Terminate();
    }
    int i = 0, j = 0, k = 0;
    while (line[k] != '\0')
    {
        M[RA + i][j++] = line[k++];
        if (j == 4)
        {
            j = 0;
            i++;
        }
    }
}

void writeData()
{
    char buff[40];
    int ra = RA, k = 0;
    if (LLC > tll)
    {
        EM = 2;
        printf("Line Limit Exceeded\n");
        Terminate();
    }
    while (1)
    {
        for (int i = 0; i < 4; i++)
        {
            if (M[ra][i] == '_')
                break;
            buff[k++] = M[ra][i];
        }
        if (M[ra][0] == '_')
            break;
        ra++;
    }
    buff[k] = '\0';
    fprintf(fout, "%s\n", buff);
    printf("%s\n", buff);
}

int main()
{
    srand(time(0));
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "w");
    if (!fin || !fout)
    {
        printf("Error opening file.\n");
        return 1;
    }
    load();
    fclose(fin);
    fclose(fout);
    return 0;
}
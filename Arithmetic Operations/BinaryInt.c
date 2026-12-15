/*
* Honor Pledge
* I pledge that I have completed this project on my own, that the code
* below is my own work, and that I have not given or received any
* unauthorized assistance (from another person, an AI tool, or any
* outside source) in writing it.
*
* Name: Alyssa Knez
* NID: al683193@ucf.edu
*/

#include "BinaryInt.h"

// Internal representation stores bits so that coefficient of 2^i is at index i.

/**
 *   Initializes BinInt[] so that the elements correspond to the binary
 *   representation of the low 32 bits of integer Src.
 * 
 *   Pre:   BinInt[] is of dimension 32
 *   Post:  For i = 0 to 31, BinInt[i] == 2^i bit of Src
 */
void BI_Create(uint8_t BinInt[], int64_t Src) {
   
    //Made int32 to uint32
   uint32_t Mask = 0x01;
   for (int pos = 0; pos < NUM_BITS; pos++) {
      BinInt[pos] = ( Src & Mask) ? 1 : 0;
      Mask = Mask << 1;
   }
}

/**
 *   Computes sum of the signed/unsigned integer values.
 * 
 *   Pre:   Sum[], Left[] and Right[] are of dimension 32
 *          Left[] and Right[] store 2's complement or unsigned representations
 *          DR matches the representation of both Left[] and Right[]
 *   Post:  Sum[] == Left[] + Right[], if possible
 *   Ret:   false if overflow occurs when computing sum of Left[] and Right[];
 *          true otherwise
 */
bool BI_Add(uint8_t Sum[], const uint8_t Left[], 
		const uint8_t Right[], enum DataRep DR) 
{
    int carry = 0;

    for (int i = 0; i < NUM_BITS; i++) {
        int total = Left[i] + Right[i] + carry;
        carry = total / 2;
        Sum[i] = total % 2;
    }

    //Unsigned overflow
    if (DR == UNSIGNED) {
        return carry == 0;
    }
    //Signed overflow, both operands of same sign
    else {
        return !(Left[31] == Right[31] && Left[31] != Sum[31]);
    }
}

/**
 *   Computes difference of the signed/unsigned integer values.
 * 
 *   Pre:   Diff[], Left[] and Right[] are of dimension 32
 *          Left[] and Right[] store 2's complement or unsigned representations
 *          DR matches the representation of both Left[] and Right[]
 *   Post:  Diff[] == Left[] - Right[], if possible
 *   Ret:   false if overflow occurs when computing difference of Left[]
 *          and Right[]; true otherwise 
 */
bool BI_Sub(uint8_t Diff[], const uint8_t Left[], 
		const uint8_t Right[], enum DataRep DR) 
{
    //Subtraction as Left + (~Right) + 1
    //Avoids calling BI_Neg
    int carry = 1; //Is the +1

    for (int i = 0; i < NUM_BITS; i++) {
        int total = Left[i] + (1 - Right[i]) + carry; //1 - Right[i] flips the bit
        Diff[i] = total % 2;
        carry = total / 2;
    }

    //Unsigned, no carry means a borrow occurred
    //Left < Right
    if (DR == UNSIGNED) {
        return carry == 1;
    }
    //Signed overflow, have different signs
    else {
        //Same sign produces a resujlt with the opposite sign
        //meaning it overflows, so it returns false
        return !(Left[31] != Right[31] && Diff[31] != Left[31]);
    }
}

/**
 *   Computes negation of 2's complement representation of integer value.
 * 
 *   Pre:   Neg[] and Right[] are of dimension 32
 *          Right[] stores a 2's complement representation
 *   Post:  Neg[] = -Right[]
 *   Ret:   false if negation cannot be correctly represented; 
 *          true otherwise
 */
bool BI_Neg(uint8_t Neg[], const uint8_t Right[]) {
    int carry = 1;

    for (int i = 0; i < NUM_BITS; i++) {
        int total = (1 - Right[i]) + carry; //Invert the bit and add carry
        Neg[i] = total % 2;
        carry = total / 2;
    }

    //Overflow so it returns false only when the input is the minimum
    //2's complement value
    return !(Right[31] == 1 && Neg[31] == 1);
}

/**
 *   Converts a BinInt[] to its decimal representation.
 * 
 *   Pre:   Num[] is of dimension 32
 *          Num[] stores a 2's complement or unsigned representation
 *          DR matches the representation of Num[]
 *   Ret:   The decimal value.
 */
int64_t BI_ToDecimal(uint8_t Num[], enum DataRep DR)
{
	//Sum 2^i of the bits
    //Top has weight of -2^31 instead of +2^31
    int64_t result = 0;

    for (int i = 0; i < NUM_BITS; i++) {
        if (Num[i] == 1) {
            //Uses int64_t so 2^31 fits without overflow
            int64_t weight = (int64_t)1 << i;
            if (DR == SIGNED && i == NUM_BITS - 1) {
                result -= weight;
            }
            else {
                result += weight;
            }
        }
    }

    return result;
}


/**
 *   Prints the binary representation, with formatting.
 * 
 *   Pre:   fp is open on an output stream
 *          BinInt[] is of dimension 32 and stores a 2's complement
 *          or unsigned representation
 *          prefix and suffix are each NULL or point to a C-string
 *   Post:  the bits represented in BinInt[] have been written, preceded by
 *          prefix (if not NULL) and followed by suffix (if not NULL)
 */
void BI_fprintf(FILE* fp, const uint8_t BinInt[], char* prefix, char* suffix) {
   
    //Changed fputs instead of fprintf
    //Can break if there is a % character in the string
   if ( prefix != NULL)
      fputs(prefix, fp);
      
   for (int pos = NUM_BITS - 1; pos >= 0; pos--) {
       if ( pos < NUM_BITS - 1 && pos % 4 == 3 )
          fprintf(fp, " ");
     
      fprintf(fp, "%"PRIu8, BinInt[pos]);
   }
   
   //Changed fputs for fprintf
   if ( suffix != NULL)
      fputs(suffix, fp);
}

int main(void) {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        printf("Error: could not open input.txt\n");
        return 1;
    }

    FILE *out = fopen("output.txt", "w");
    if (!out) {
        printf("Error: could not open output.txt\n");
        fclose(fp);
        return 1;
    }

    char line[256];
    uint8_t A[NUM_BITS], B[NUM_BITS], R[NUM_BITS];
    bool ok;

    while (fgets(line, sizeof(line), fp)) {
        int64_t srcA = 0, srcB = 0;
        char opStr[16], repStr[16];

        if (sscanf(line, "A = %" SCNd64 " B = %" SCNd64 " OP = %15s REP = %15s",
                   &srcA, &srcB, opStr, repStr) != 4) {
            fprintf(out, "Skipping invalid line: %s", line);
            continue;
        }

        enum DataRep rep = (strcmp(repStr, "UNSIGNED") == 0) ? UNSIGNED : SIGNED;

        BI_Create(A, srcA);
        BI_Create(B, srcB);

        if (strcmp(opStr, "ADD") == 0) {
            ok = BI_Add(R, A, B, rep);
            fprintf(out, "Operation: ADD (%s)\n", rep == SIGNED ? "SIGNED" : "UNSIGNED");
            BI_fprintf(stdout, A, "A = ", "\n");
            BI_fprintf(stdout, B, "B = ", "\n");
            BI_fprintf(stdout, R, "Result = ", "\n");
            fprintf(out, "Decimal: %" PRId64 "\n", BI_ToDecimal(R, rep));
        }
        else if (strcmp(opStr, "SUB") == 0) {
            ok = BI_Sub(R, A, B, rep);
            fprintf(out, "Operation: SUB (%s)\n", rep == SIGNED ? "SIGNED" : "UNSIGNED");
            BI_fprintf(stdout, A, "A = ", "\n");
            BI_fprintf(stdout, B, "B = ", "\n");
            BI_fprintf(stdout, R, "Diff = ", "\n");
            fprintf(out, "Decimal: %" PRId64 "\n", BI_ToDecimal(R, rep));
        }
        else if (strcmp(opStr, "NEG") == 0) {
            ok = BI_Neg(R, A);
            fprintf(out, "Operation: NEG (%s)\n", rep == SIGNED ? "SIGNED" : "UNSIGNED");
            BI_fprintf(stdout, A, "A = ", "\n");
            BI_fprintf(stdout, R, "-A = ", "\n");
            fprintf(out, "Decimal: %" PRId64 "\n", BI_ToDecimal(R, rep));
        }
        else {
            printf("Unknown operation: %s\n", opStr);
        }

        fprintf(out, "------------------------------------------------\n");
    }

    fclose(fp);
    fclose(out);
    return 0;
}
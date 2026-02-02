# Loop demo: sum 1+1+1 (counter=3, each iteration adds 1)
# Expected output: R2 = 3

MOVI R0 3    # R0 = counter = 3
MOVI R1 1    # R1 = increment = 1

# loop starts at instruction 4 (after MOVI R1 1)
ADD R2 R2 R1   # R2 += R1
SUB R0 R0 R1   # R0 -= R1 (decrement counter), sets ZF if R0==0
JNZ 6          # Jump back to ADD instruction if R0 != 0

HALT

CC = gcc
CFLAGS = -O3 -Wall -Wextra -std=c11
LDFLAGS = -lm

all: verify pdf

verify: src/verify_layer_model.c
	$(CC) $(CFLAGS) src/verify_layer_model.c -o verify_layer_model $(LDFLAGS)
	./verify_layer_model
        
        gcc -O3 -std=c11 src/verify_collatz_rhythm.c -o verify_collatz_rhythm && ./verify_collatz_rhythm
pdf: paper/reviewedprime.tex
	cd paper && pdflatex -interaction=nonstopmode reviewedprime.tex
        cd paper && pdflatex -interaction=nonstopmode 549balance375.tex
clean:
	rm -f verify_layer_model paper/*.aux paper/*.log paper/*.out paper/*.pdf

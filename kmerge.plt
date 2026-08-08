set title "Merging k Sorted Arrays"
set xlabel "Number of Arrays (k)"
set ylabel "Execution Time (seconds)"
set grid

plot "kmerge.dat" using 1:2 with linespoints title "Method 1 - Sequential Merge", \
     "kmerge.dat" using 1:3 with linespoints title "Method 2 - Pairwise Merge"

pause -1
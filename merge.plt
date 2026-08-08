set title "Merge Sort vs 3-Way Merge Sort"
set xlabel "Input Size (n)"
set ylabel "Execution Time (seconds)"
set grid

plot "merge.dat" using 1:2 with linespoints title "Normal Merge Sorting", \
     "merge.dat" using 1:3 with linespoints title "Modified 3-Way Merge Sorting"

pause -1
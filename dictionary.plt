set title "Search Operation - Dictionary Implementations"
set xlabel "Input Size (n)"
set ylabel "Execution Time (seconds)"
set grid

plot "dictionary.dat" using 1:2 with linespoints title "Unsorted Array", \
     "dictionary.dat" using 1:3 with linespoints title "Sorted Array", \
     "dictionary.dat" using 1:4 with linespoints title "Unsorted SLL", \
     "dictionary.dat" using 1:5 with linespoints title "Sorted SLL", \
     "dictionary.dat" using 1:6 with linespoints title "Unsorted DLL", \
     "dictionary.dat" using 1:7 with linespoints title "Sorted DLL"

pause -1
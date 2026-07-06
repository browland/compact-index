# Compact Index

A simple C data structure for storing values into a sorted index.  Multiple values can be associated with a key, and the index dynamically grows as values are added.
Backed by an array which is dynamically managed for compact layout of entries in memory.

## To do
* get() currently returns an Entry which we probably shouldn't, we should probably create another struct to wrap the indexedValues array with size
* typedefs for opaque structs?
* Should probably name exported things with more specific names so they're less likely to clash

'''
I want something like:
		{1, {4, 6, 3}},
		{2, {5, 9}},
		{3, {1, 8}},
		{4, {1, 9}},
		{5, {7, 6, 2}},
		{6, {9, 8, 1, 5}},
		{7, {8, 5}},
		{8, {7, 6, 3}},
		{9, {6, 2, 4}},

which represents a 3x3 grid
but for 4x4 and 5x5 etc


but how hard is that

just make a 2D List, and count the connections up down left right if exists then add to some grid Dictionary
'''

grid = []
# make a 2D List
for i in range(0,5):
	grid.append([5*i+x for x in range(1,6)])
# count the connections up down left right
# if exists then add to grid Dictionary

connections_dict = {}
squareWidth = len(grid)

# come back to IG
def insert_connection(dictionary, key, value): 
	if (dictionary.get(key) != None):
		dictionary[key].append(value)
	else:
		dictionary[key] = [value]
	return dictionary

for y in range(0, squareWidth):
	for x in range(0, squareWidth):
		key = grid[y][x]
		# check up
		if y-1 >= 0:
			connection = grid[y-1][x]
			# this feels bad but okay
			connections_dict = insert_connection(connections_dict, key, connection)
				
		# check down
		if y+1 < squareWidth:
			connection = grid[y+1][x]
			connections_dict = insert_connection(connections_dict, key, connection)
		# check left
		if x-1 >= 0:
			connection = grid[y][x-1]
			connections_dict = insert_connection(connections_dict, key, connection)
		# check right
		if x+1 < squareWidth:
			connection = grid[y][x+1]
			connections_dict = insert_connection(connections_dict, key, connection)
corners = 0
edges = 0
points = 0
total = 0
for k,v in connections_dict.items():
	if len(v) == 2:
		corners+=1
	elif len(v) == 3:
		edges+=1
	elif len(v) == 4:
		points+=1
	else:
		print("You suck at coding")
	#print(k, ": ", v)
print("Corners (expect 4): ", corners)
print("Edges (expect 12): ", edges)
print("Points (expect 9): ", points)
print("Total (expect 25): ", edges+points+corners)


### Format the output so I can use it in my test code {key, {values}}
for k,v in connections_dict.items():
	print("{", k, ", {",  end='', sep='')
	for i in range(0, len(v)):
		"except for the last value"
		if (i != len(v)-1):
			print(v[i], ",", end='')
		else:
			print(v[i], "}},")

print("EXPECTED OUTPUT")
for k,v in connections_dict.items():
	if len(v) != 4:
		print(k, ",", sep='', end='')

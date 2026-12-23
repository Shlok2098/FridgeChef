# FridgeChef

A console program in C that suggests recipes from the ingredients you already have. It ranks each recipe by how much of it you can make and lists what's missing.

Made as a group project for Software Development Fundamentals 1 (SDF-1) at JIIT Noida, first semester, 2026.

## What it does

- Saves your ingredients to `pantry.txt`, so they are still there next time
- Loads recipes from `recipes.txt`
- Works out a match percentage for each recipe and sorts the best matches first
- Can show vegetarian recipes only

## Run it

```
gcc -std=c99 fridgechef.c -o fridgechef
./fridgechef
```

On Windows, run `fridgechef.exe`. Keep `recipes.txt` in the same folder.

## Example

With eggs, bread, milk and onion in the pantry:

```
French Toast (67%) | 15 min | Veg | missing: sugar
Onion Sandwich (67%) | 10 min | Veg | missing: butter
Omelette (50%) | 10 min | Non-veg | missing: tomato salt
```

## Recipe format

One recipe per line: name, minutes, veg (1) or non-veg (0), number of ingredients, then the ingredients. Use underscores instead of spaces.

```
French_Toast 15 1 3 bread milk sugar
```

## C concepts used

Structures, arrays, strings, pointers, dynamic memory, file handling and bubble sort.

## Known limits

- `Eggs` and `eggs` count as different ingredients
- Ingredients must be one word, such as `green_chilli`
- Names of 30 or more characters are not handled safely
- Holds up to 50 recipes and 50 pantry items

## Credits

Group project by three students. The code was written with AI.

# How to use the visualizer

> 🎯 Pick a program, watch it run line by line, read its notes, then write it yourself.

## Watch a program

Open any program from a topic, or press **Ctrl K** to search. The code is on the left and the animation is on the right. The values are real: the site compiles your C++ file and records what every line did.

| Key | What it does |
|---|---|
| → and ← | Next and previous step |
| Shift + → | Step over a function call |
| Space | Play or pause |
| Home and End | First and last step |

- Click a **line number** to jump to the next time that line runs.
- **Blue** cells are being read, **amber** cells are being written, **green** cells just changed.
- **Dry-run table** lists every step with its values. Click a row to go there.
- **Call tree** draws recursion with the arguments and results of each call.
- **Concept** appears on heap and string programs. It is a hand-made animation of the idea, separate from the dry run.
- **Record** limits the dry run to one function. Use it when a program is long.

You can edit the code or the input and press **Run**. The new version is recorded and animated. Your files are not changed.

## Practise

Switch to **Practice**. The problem, notes and dry run stay on the left while you write on the right.

1. **Write the functions** removes every function body and keeps `main()`.
2. **Fill the gaps** removes only some key lines.
3. **From scratch** gives an empty `main()`.

**Check** compares your output with the original program. **Dry run mine** animates your own code, which is the fastest way to find a bug. Drafts and progress are saved in this browser.

## Read the notes

Every note shows its programs with **Visualize** and **Practice** buttons. The code in the notes is read from `DSA Patterns`, so it is always the same as the file.

## Change the theme

Use the button at the top right. **Paper** is light, **Midnight** is dark, and **Chalkboard** is a green slate with chalk colours. Blue, amber and green mean the same thing in every theme.

## Add or change a program

1. Save the `.cpp` file in `DSA Patterns`, for example `Graph/Exercises/23_my_idea.cpp`.
2. The site picks it up within a few seconds. A program that no note mentions is added to the end of that topic's Algorithms note.
3. Run `npm run notes:pdf` to put the change into the PDFs too.

If the program reads input, add a sample to `data/stdin.json`.

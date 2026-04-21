# Finder Quick Action setup (macOS)

This lets you select images in Finder and run `autophoto` from the **Quick Actions** menu.

## 1) Build the binary
From the project folder:

```bash
make
```

You should now have `./autophoto`.

## 2) Create a small wrapper script
This avoids hard‑coding a working directory in Automator.

Create a file named `autophoto_wrapper.sh` somewhere stable (for example, inside this project):

```bash
#!/usr/bin/env bash
set -euo pipefail

# Absolute path to the compiled binary
BIN="/Users/gergoszabo/LocalOnly/autophoto/autophoto"

# Pass every selected file to the binary
"$BIN" "$@"
```

Then make it executable:

```bash
chmod +x /Users/gergoszabo/LocalOnly/autophoto/autophoto_wrapper.sh
```

## 3) Create the Quick Action in Automator

1. Open **Automator**.
2. Choose **New Document** → **Quick Action**.
3. At the top of the workflow:
   - **Workflow receives current**: `image files`
   - **in**: `Finder`
4. Add the action **Run Shell Script**.
5. Set **Shell** to `/bin/bash` (or `/bin/zsh`).
6. Set **Pass input** to `as arguments`.
7. Replace the script body with:

```bash
/Users/gergoszabo/LocalOnly/autophoto/autophoto_wrapper.sh "$@"
```

8. Save it with a name like **Auto Photo**.

## 4) Use it

In Finder, select one or more images → **Quick Actions** → **Auto Photo**.

The processed files are saved next to each original as `*_a` (e.g., `photo_a.jpg`).

## Notes
- If you move the project folder, update the paths in `autophoto_wrapper.sh` and the Automator script.
- If you prefer, you can place the compiled binary in `/usr/local/bin` or `/opt/homebrew/bin` and call it directly in Automator.

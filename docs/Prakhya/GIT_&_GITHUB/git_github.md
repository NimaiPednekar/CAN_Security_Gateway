# Git & GitHub Made Simple

Built from the freeCodeCamp video [Git & GitHub Crash Course for Beginners (2026)](https://www.youtube.com/watch?v=mAFoROnOfHs). 

## Git vs GitHub The difference between the two 

**Git**

- A program that runs on your computer.
- Records the history of your files.
- Works without internet.
- Think of it as a diary of every change you make.

**GitHub**

- A website.
- Stores repositories online and helps people work together.
- Needs internet.
- Think of it as a shared cupboard where copies of diaries are kept.

You normally use both: Git records the work, GitHub shares it.

## Workflow

1. **Working directory.** This is the folder we work in like editing, adding, deleting. Git records everthing but it never saves them. 
2. **Staging area.** it is like a listing area where we keep our project which needs to be updated in later changes and commit. too add changes into staging use `git add`.
3. **Local repository.** the local copy stored on the pc is called local repository , once commit is done its visible to all and is permanent change. COMMAND: `git commit -m "message"`.
4. **Remote repository.** The online copy of the project which is visible to all. Command: `git push origin <branch>`.

## Commands by purpose

### Getting set up

- **To check if Git is installed:** `git --version`if already installed will return the version of the installed git.
- **Make current folder a repository:** `git init`
- **Copy a repository from GitHub:** `git clone <url>`
- **To see what changed in the repository:** `git status`
  (Shows new, edited, deleted and staged files.)

### Tracking and Recording changes

- **Stage one file:** `git add <filename>`
- **Stage everything in this folder and below:** `git add .`
- **Stage everything in the whole repository:** `git add -A` or `git add --all`
- **Save staged changes:** `git commit -m "message"`


### reverting or undoing things

- **Staged the wrong file:** `git reset <file>`
  The file leaves the staging area and the edit will stay .
- **Last commit was a mistake and not pushed:** `git reset HEAD~1`
  The commit is removed but the edits stay in the files.
- **If a commit was pushed by mistake:** `git revert <id>`
  A new commit cancels it, old history stays.

We use `reset` for private history and `revert` for shared history.

### Removing files

- **Deleting a file and stage the deletion:** `git rm <file>`
  the file will be deleted from the disck and the commit.
- **Delete even if it has unsaved changes:** `git rm --force <file>`
- **Stop tracking a file but keep it on disk:** `git rm --cached <file>`
- **Delete a whole folder:** `git rm -r <folder>`

### Branches

A branch is type of a separate , prototype of thing where we can try changes but the main project and file wont be affected, merge it if its complete.

- **List local branches:** `git branch`
- **List local and remote branches:** `git branch -a`
- **Create a branch:** `git branch <name>`
- **Move to a branch:** `git checkout <name>`
- **Bring another branch into the current one:** `git merge <name>`

### Stashing half-done work
stashing is like a stack of work which is saved there for future editing and updating 
- **To stash a work:** `git stash` (the stash is kept)
- **Take it back and delete the stash:** `git stash pop`
- **Take it back and keep the stash:** `git stash apply`
- **Delete the stash:** `git stash drop`

### Sharing with GitHub

- **Send a commits up:** `git push`
  Does not change your files.
- **Download new commits and look first:** `git fetch`
  Does not change your files.
- **Download and combine in one step:** `git pull`
  Changes your files, because it is fetch plus merge.

## Getting the work reviewed

A pull request is a request on GitHub: "to get the work checked once its completed."

- Create a separate branch, make your commits there, and push the branch to GitHub.
- On GitHub, open a pull request that proposes merging your branch into main.
- Reviewers go through the changed lines and leave comments or request fixes.
- Once the reviewers approve, the branch is merged into main and the work becomes part of the main project.

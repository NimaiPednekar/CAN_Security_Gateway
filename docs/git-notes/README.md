# Notes for Git and Github

Source: [Git & GitHub Crash Course for Beginners [2026]](https://www.youtube.com/watch?v=mAFoROnOfHs)

## Difference between Git and Github

Git is used for local version control of files and directories.

Github is used to host repositories wherein multiple collaborators can contribute and manage files.
It runs on cloud servers.

Git and Github are often used together in projects.

## Workflow

1. Working Directory: The folder in which you are working in your project.
2. Stage: Changes are ready and they can move on to the next step.
3. Local Repo: Temporary area where files sit between working directory and remote repository.
4. Remote Repo: Local changes are pushed / synced with the remote repository.

```
# Staging is done by:
git add <file>

# Now changes are final so to save / commit them:
git commit -m <message>

# Finally to sync with the remote repo:
git push origin <branch>
```

## Common Git Commands:

```
# Checking if git is installed correctly:

git status


# Initializing a local repository:

git init


# Cloning a remote repo:

git clone <link>


# To check status of modified, untracked or deleted files/folders:

git status


# Git add variations:

git add -all        # Stages all modified, new and deleted files in the repo (or git add -A)

git add .           # Only stages files/folders from the current location

git add *           # Only stages files/folders from the current location

git add <file>      # Stages a specific file


# Undo staged changes / commits:

git reset <file>    # Unstages the file

git reset HEAD~     # Undo the last commit and unstage all the staged files in that commit

git revert          # Creates a new commit which corrects the old commit - All commits are preserved


# Git rm variations:

git rm <file>           # Removes and stages at the same time

git rm --force <file>   # Completely deletes the file

git rm --cached <file>  # Only removes the file from staging

git rm -r <FOLDER>      # Removes and stages a folder


# Branching

git branch              # Lists all local branches

git branch -a           # Lists local as well as remote branches

git branch <name>       # Creates a branch called <name>

git checkout <name>     # Switches to the branch called <name>

git merge <branch>      # Merges <branch> into the branch you are currently in

git stash               # Creates a safe storage of changes. Used when local changes are not committed but need to switch to another branch

git stash pop           # Applies the stash and deletes it

git stash apply         # Only applies the stash

git stash drop          # Removes stash

git rebase <branch>     # 1. Goes back to the common commit of feature(the branch from where rebase was called) and <branch>
                        # 2. Sets aside all commits in feature from that point, applies commits from <branch> into feature.
                        # 3. Then finally applies the commits which were set aside. 
                        # 4. Used for clean git trees in place of merge - Use carefully when multiple collaborators are present 
                             as it changes commit hashes as well.


# Syncing Remote and Local repo:

git push                # Sending local changes to remote repo

git fetch               # Bringing remote changes into local repo but not merging them yet

git pull                # Fetching plus merging
```

## Pull Requests:
1. Used for management of branches in the repo.
2. Some changes are made in a branch, open a pull request so that those changes can be reviewed and merged into main if 
   there are no problems.


### GIT & GITHUB Notes 
## 1. What are Git and GitHub?

### Git

-   Git is a **version control system**.
-   It tracks changes made to files in a project.
-   It helps us see what changed and when it changed.
-   We can go back to an earlier version when needed.

### GitHub

-   GitHub is an online platform where Git repositories can be stored.
-   It helps team members share code and work together.
-   It provides a remote place to keep project files and their history.

**In simple words:** - **Git** manages and tracks changes on your
computer. - **GitHub** helps you store and share your Git project
online.

## 2. What is a Repository?

A **repository (repo)** is a place where project files and their version
history are stored.

A repository can be: - **Local repository:** stored on your computer. -
**Remote repository:** stored on an online service such as GitHub.

## 3. Create a Git Repository

Move into your project folder and run:

``` bash
cd cdac-project
git init
```

-   `cd cdac-project` moves into the project directory.
-   `git init` creates a new local Git repository in that directory.

## 4. Check the Status

``` bash
git status
```

This command shows the current state of your project, including: - Files
that are not tracked by Git. - Files that have been modified. - Files
that are staged and ready to commit.

## 5. The Three Main Areas in Git

Git work usually moves through three areas:

1.  **Working directory:** where you create or modify files.
2.  **Staging area:** where you select changes for the next commit.
3.  **Repository:** where committed snapshots are stored.

Typical flow:

``` text
Working Directory  --git add-->  Staging Area  --git commit-->  Repository
```

## 6. Add Files to the Staging Area

The `git add` command selects changes for the next commit.

``` bash
git add filename
```

Stages one particular file.

``` bash
git add .
```

Stages new and modified files under the current directory. It does not
stage changes outside that directory.

``` bash
git add -A
```

Stages all changes in the repository, including additions,
modifications, and deletions.

## 7. Commit Changes

A **commit** is a saved snapshot of the staged changes in the local
repository.

``` bash
git commit -m "first commit"
```

-   `git commit` saves the staged changes.
-   `-m` lets you write a short message describing the changes.

A commit is saved locally. It is not automatically uploaded to GitHub.

## 8. Undo or Remove Changes

### Unstage a file

``` bash
git reset HEAD filename
```

This removes the file's changes from the staging area but keeps the
changes in the working directory.

### Unstage all staged changes

``` bash
git reset
```

This unstages changes while keeping the working-directory edits.

### Remove a file from Git and from the working directory

``` bash
git rm filename
```

This stages the file's deletion and removes the file from the working
directory.

### Force removal

``` bash
git rm -f filename
```

Forces removal when Git would otherwise refuse, such as when the file
has staged or working-tree changes.

### Remove a file only from Git tracking

``` bash
git rm --cached filename
```

This removes the file from Git's index but keeps the file on your
computer.

### Remove a folder and its contents

``` bash
git rm -r foldername
```

The `-r` option removes a directory recursively.

### Important note about `git reset --hard`

``` bash
git reset --hard
```

This resets the staging area and working directory to the selected
commit (the current `HEAD` if no commit is specified). It can
permanently discard uncommitted changes. Use it carefully.

## 9. View Commit History and File Changes

### View commit history

``` bash
git log
```

Shows the commit history, including commit IDs, authors, dates, and
messages.

A shorter view is:

``` bash
git log --oneline
```

### View changes that are not staged

``` bash
git diff
```

Shows differences between the working directory and the staging area.

### View staged changes

``` bash
git diff --staged
```

Shows changes that are staged and will be included in the next commit.

## 10. Branching

A **branch** is a separate line of development in a repository.

Branches let developers work on features or fixes without directly
changing the main branch. This makes development and testing more
organized.

### List branches

``` bash
git branch
```

Shows the local branches. The current branch is marked with `*`.

### Create a branch

``` bash
git branch development
```

Creates a branch named `development`.

### Switch to a branch

``` bash
git checkout development
```

Switches to the `development` branch.

A newer alternative is:

``` bash
git switch development
```

### Create and switch to a branch in one command

``` bash
git checkout -b feature
```

Creates the `feature` branch and switches to it.

## 11. Merge

**Merging** combines the changes from one branch into another.

For example, to merge `development` into `main`:

``` bash
git switch main
git merge development
```

First, switch to the branch that should receive the changes. Then run
`git merge` with the branch whose changes you want to bring in.

### Merge conflict

A **merge conflict** happens when Git cannot automatically combine
changes---for example, when two branches make different changes to the
same part of a file.

To resolve it: 1. Open the file with the conflict. 2. Decide which
changes should remain, or combine them. 3. Remove the conflict markers.
4. Save the file. 5. Stage the resolved file using `git add filename`.
6. Complete the merge with a commit if Git asks for one.

## 12. Local and Remote Repositories

-   **Local repository:** the Git repository on your computer.
-   **Remote repository:** a repository hosted elsewhere, commonly on
    GitHub.

Remote commands help you exchange changes between these repositories.

## 13. Push, Fetch, and Pull

### Push

``` bash
git push
```

Uploads your local commits to a remote repository.

For the first push of a new branch, you may use:

``` bash
git push -u origin branchname
```

Here, `origin` is a commonly used name for the remote repository.

### Fetch

``` bash
git fetch
```

Downloads new commits and references from the remote repository. It does
**not** merge those changes into your current branch.

### Pull

``` bash
git pull
```

Fetches changes from the remote repository and integrates them into the
current branch. By default, this usually means fetch followed by merge.

**Remember:** - `push` = send local commits to the remote. - `fetch` =
download remote updates, without merging them into your current
branch. - `pull` = fetch and integrate remote updates.

## 14. Stash

**Stash** temporarily saves changes that you have not committed, so you
can switch branches or work on something else.

### Save current changes

``` bash
git stash
```

Saves tracked-file changes and cleans them from the working directory.
Untracked files are not included by default.

To include untracked files:

``` bash
git stash -u
```

### See saved stashes

``` bash
git stash list
```

Shows the stashes saved in the repository.

### Apply the latest stash and remove it from the stash list

``` bash
git stash pop
```

Applies the latest stash and removes it from the stash list if it
applies successfully.

### Apply the latest stash but keep it in the list

``` bash
git stash apply
```

Applies the latest stash without removing it from the stash list.

### Delete a stash

``` bash
git stash drop
```

Removes the latest stash from the stash list.

## 15. Revert

`git revert` is used to undo the changes introduced by an earlier
commit.

``` bash
git revert commit_id
```

It creates a **new commit** that reverses the selected commit's changes.
The earlier commit remains in the history.

This is different from `git reset`, which moves the current branch
reference and can also change the staging area or working directory.

## 16. Quick Command Revision

  -----------------------------------------------------------------------
  Command                             Use
  ----------------------------------- -----------------------------------
  `git init`                          Create a local Git repository

  `git status`                        Check the current state of files

  `git add filename`                  Stage one file

  `git add .`                         Stage changes under the current
                                      directory

  `git add -A`                        Stage all repository changes

  `git commit -m "message"`           Save staged changes as a commit

  `git reset`                         Unstage changes

  `git reset --hard`                  Reset staged and working changes;
                                      may discard work

  `git rm filename`                   Remove a file and stage its
                                      deletion

  `git rm --cached filename`          Stop tracking a file but keep it
                                      locally

  `git log`                           View commit history

  `git diff`                          View unstaged changes

  `git branch`                        List local branches

  `git checkout branchname`           Switch branches

  `git merge branchname`              Merge another branch into the
                                      current branch

  `git push`                          Upload local commits

  `git fetch`                         Download remote updates without
                                      merging

  `git pull`                          Fetch and integrate remote updates

  `git stash`                         Temporarily save uncommitted
                                      tracked changes

  `git stash pop`                     Apply and remove the latest stash

  `git stash apply`                   Apply a stash and keep it in the
                                      list

  `git stash drop`                    Delete the latest stash

  `git revert commit_id`              Undo a commit by creating a new
                                      commit
  -----------------------------------------------------------------------

## 17. Basic Git Workflow

A simple workflow for making and uploading a change:

``` bash
# 1. Check the current status
git status

# 2. Stage your changes
git add .

# 3. Check what is staged
git status

# 4. Commit your changes
git commit -m "Add project files"

# 5. Upload commits to GitHub
git push
```

If the project is not connected to a remote repository yet, add the
GitHub remote first:

``` bash
git remote add origin <repository-url>
```

Then push the branch, for example:

``` bash
git push -u origin main
```

Replace `<repository-url>` with your GitHub repository URL. Your default
branch may have a different name, so use the correct branch name.

------------------------------------------------------------------------



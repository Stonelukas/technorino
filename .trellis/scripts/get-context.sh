#!/bin/bash
# Get session context for Pi/Trellis workflow
# Usage: ./get-context.sh [--json]

set -e

REPO_ROOT=$(git rev-parse --show-toplevel 2>/dev/null || pwd)
TRELLIS_DIR="$REPO_ROOT/.trellis"

resolve_path() {
    case "$1" in
        /*) printf '%s\n' "$1" ;;
        *) printf '%s/%s\n' "$REPO_ROOT" "$1" ;;
    esac
}

if [[ ! -d "$TRELLIS_DIR" ]]; then
    echo "Trellis not initialized. Run the trellis init script first."
    exit 1
fi

DEVELOPER=""
if [[ -f "$TRELLIS_DIR/.developer" ]]; then
    DEVELOPER=$(cat "$TRELLIS_DIR/.developer")
fi

CURRENT_TASK=""
CURRENT_TASK_ABS=""
if [[ -f "$TRELLIS_DIR/.current-task" ]]; then
    CURRENT_TASK=$(cat "$TRELLIS_DIR/.current-task")
    CURRENT_TASK_ABS=$(resolve_path "$CURRENT_TASK")
fi

BRANCH=$(git branch --show-current 2>/dev/null || echo "unknown")
UNCOMMITTED=$(git status --porcelain 2>/dev/null | wc -l | tr -d ' ')
RECENT_COMMITS=$(git log --oneline -5 2>/dev/null || echo "(no commits)")

if [[ "$1" == "--json" ]]; then
    cat << EOF
{
  "developer": "$DEVELOPER",
  "git": {
    "branch": "$BRANCH",
    "uncommittedChanges": $UNCOMMITTED
  },
  "currentTask": "$CURRENT_TASK"
}
EOF
    exit 0
fi

echo "========================================"
echo "SESSION CONTEXT"
echo "========================================"
echo ""

echo "## DEVELOPER"
if [[ -z "$DEVELOPER" ]]; then
    echo "Not initialized. Run: printf '%s\n' 'your-name' > .trellis/.developer"
else
    echo "Name: $DEVELOPER"
fi
echo ""

echo "## GIT STATUS"
echo "Branch: $BRANCH"
if [[ "$UNCOMMITTED" -eq 0 ]]; then
    echo "Working directory: Clean"
else
    echo "Working directory: $UNCOMMITTED uncommitted change(s)"
    git status --short | head -10
fi
echo ""

echo "## RECENT COMMITS"
echo "$RECENT_COMMITS"
echo ""

echo "## CURRENT TASK"
if [[ -z "$CURRENT_TASK" ]]; then
    echo "(none)"
else
    echo "Path: $CURRENT_TASK"
    if [[ -f "$CURRENT_TASK_ABS/task.json" ]]; then
        echo "Task JSON:"
        cat "$CURRENT_TASK_ABS/task.json"
    fi
    if [[ -f "$CURRENT_TASK_ABS/prd.md" ]]; then
        echo ""
        echo "[!] This task has prd.md - read it before implementing"
    fi
fi
echo ""

echo "## ACTIVE TASKS"
if [[ -d "$TRELLIS_DIR/tasks" ]]; then
    TASK_COUNT=0
    shopt -s nullglob
    for task_dir in "$TRELLIS_DIR/tasks"/*/; do
        if [[ -d "$task_dir" && "$(basename "$task_dir")" != "archive" ]]; then
            task_name=$(basename "$task_dir")
            status="unknown"
            if [[ -f "$task_dir/task.json" ]]; then
                status=$(jq -r '.status // "unknown"' "$task_dir/task.json" 2>/dev/null || echo "unknown")
            fi
            echo "- $task_name/ ($status)"
            TASK_COUNT=$((TASK_COUNT + 1))
        fi
    done
    if [[ $TASK_COUNT -eq 0 ]]; then
        echo "(no active tasks)"
    fi
    echo "Total: $TASK_COUNT active task(s)"
else
    echo "(no tasks directory)"
fi
echo ""

echo "## RECOMMENDED DOCS"
echo "- README.md"
echo "- docs/code-standards.md"
echo "- docs/system-architecture.md"
echo "- docs/codebase-summary.md"
echo "- .trellis/workflow.md"
echo ""

echo "## PATHS"
echo "Workspace: .trellis/workspace/$DEVELOPER/"
echo "Tasks: .trellis/tasks/"
echo "Spec: .trellis/spec/"
echo ""

echo "========================================"

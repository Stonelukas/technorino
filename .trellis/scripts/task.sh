#!/bin/bash
# Task management for Pi/Trellis workflow
# Usage: task.sh <command> [args]

set -e

REPO_ROOT=$(git rev-parse --show-toplevel 2>/dev/null || pwd)
TRELLIS_DIR="$REPO_ROOT/.trellis"
TASKS_DIR="$TRELLIS_DIR/tasks"

mkdir -p "$TASKS_DIR"

resolve_path() {
    case "$1" in
        /*) printf '%s\n' "$1" ;;
        *) printf '%s/%s\n' "$REPO_ROOT" "$1" ;;
    esac
}

repo_relative_path() {
    local abs="$1"
    case "$abs" in
        "$REPO_ROOT"/*) printf '%s\n' "${abs#$REPO_ROOT/}" ;;
        *) printf '%s\n' "$abs" ;;
    esac
}

command="${1:-help}"
shift || true

case "$command" in
    create)
        TITLE="$1"
        SLUG=""
        TYPE="fullstack"
        shift || true

        while [[ $# -gt 0 ]]; do
            case "$1" in
                --slug) SLUG="$2"; shift 2 ;;
                --type) TYPE="$2"; shift 2 ;;
                *) shift ;;
            esac
        done

        if [[ -z "$TITLE" ]]; then
            echo "Usage: task.sh create \"Title\" [--slug name] [--type frontend|backend|fullstack]" >&2
            exit 1
        fi

        if [[ -z "$SLUG" ]]; then
            SLUG=$(printf '%s' "$TITLE" | tr '[:upper:]' '[:lower:]' | tr ' ' '-' | tr -cd 'a-z0-9-')
        fi

        TASK_REL=".trellis/tasks/$(date +%y%m%d-%H%M)-$SLUG"
        TASK_DIR="$REPO_ROOT/$TASK_REL"
        mkdir -p "$TASK_DIR/context"

        DEVELOPER=$(cat "$TRELLIS_DIR/.developer" 2>/dev/null || echo "unknown")
        cat > "$TASK_DIR/task.json" << EOF
{
  "name": "$SLUG",
  "title": "$TITLE",
  "status": "planning",
  "type": "$TYPE",
  "createdAt": "$(date -Iseconds)",
  "assignee": "$DEVELOPER"
}
EOF

        printf '%s\n' "$TASK_REL"
        ;;

    init-context)
        TASK_INPUT="$1"
        TYPE="${2:-fullstack}"

        if [[ -z "$TASK_INPUT" ]]; then
            echo "Usage: task.sh init-context <task-dir> <frontend|backend|fullstack>" >&2
            exit 1
        fi

        TASK_DIR=$(resolve_path "$TASK_INPUT")
        mkdir -p "$TASK_DIR/context"

        case "$TYPE" in
            frontend)
                printf '%s\n' '{"path": ".trellis/spec/frontend/index.md", "reason": "Qt widget and UI guidance"}' > "$TASK_DIR/context/implement.jsonl"
                printf '%s\n' '{"path": ".trellis/spec/frontend/widgets.md", "reason": "Widget and settings-page patterns"}' >> "$TASK_DIR/context/implement.jsonl"
                ;;
            backend)
                printf '%s\n' '{"path": ".trellis/spec/backend/index.md", "reason": "Core architecture guidance"}' > "$TASK_DIR/context/implement.jsonl"
                printf '%s\n' '{"path": ".trellis/spec/backend/core-patterns.md", "reason": "Provider/controller/settings patterns"}' >> "$TASK_DIR/context/implement.jsonl"
                ;;
            fullstack)
                printf '%s\n' '{"path": ".trellis/spec/frontend/index.md", "reason": "Qt widget and UI guidance"}' > "$TASK_DIR/context/implement.jsonl"
                printf '%s\n' '{"path": ".trellis/spec/frontend/widgets.md", "reason": "Widget and settings-page patterns"}' >> "$TASK_DIR/context/implement.jsonl"
                printf '%s\n' '{"path": ".trellis/spec/backend/index.md", "reason": "Core architecture guidance"}' >> "$TASK_DIR/context/implement.jsonl"
                printf '%s\n' '{"path": ".trellis/spec/backend/core-patterns.md", "reason": "Provider/controller/settings patterns"}' >> "$TASK_DIR/context/implement.jsonl"
                ;;
            *)
                echo "Unknown context type: $TYPE" >&2
                exit 1
                ;;
        esac

        printf '%s\n' '{"path": ".trellis/spec/guides/code-review.md", "reason": "Implementation review checklist"}' > "$TASK_DIR/context/check.jsonl"
        printf '%s\n' '{"path": ".trellis/spec/guides/build-and-verify.md", "reason": "Build and verification commands"}' >> "$TASK_DIR/context/check.jsonl"

        echo "Context initialized for $TYPE"
        ;;

    add-context)
        TASK_INPUT="$1"
        PHASE="$2"
        SPEC_PATH="$3"
        REASON="$4"

        if [[ -z "$TASK_INPUT" || -z "$PHASE" || -z "$SPEC_PATH" || -z "$REASON" ]]; then
            echo "Usage: task.sh add-context <task-dir> <phase> <path> <reason>" >&2
            exit 1
        fi

        TASK_DIR=$(resolve_path "$TASK_INPUT")
        printf '{"path": "%s", "reason": "%s"}\n' "$SPEC_PATH" "$REASON" >> "$TASK_DIR/context/$PHASE.jsonl"
        echo "Added $SPEC_PATH to $PHASE context"
        ;;

    start)
        TASK_INPUT="$1"
        if [[ -z "$TASK_INPUT" ]]; then
            echo "Usage: task.sh start <task-dir>" >&2
            exit 1
        fi

        TASK_DIR=$(resolve_path "$TASK_INPUT")
        TASK_REF=$(repo_relative_path "$TASK_DIR")
        printf '%s\n' "$TASK_REF" > "$TRELLIS_DIR/.current-task"

        if [[ -f "$TASK_DIR/task.json" ]]; then
            jq '.status = "in-progress"' "$TASK_DIR/task.json" > "$TASK_DIR/task.json.tmp"
            mv "$TASK_DIR/task.json.tmp" "$TASK_DIR/task.json"
        fi

        echo "Started task: $TASK_REF"
        ;;

    finish)
        CURRENT=$(cat "$TRELLIS_DIR/.current-task" 2>/dev/null || echo "")

        if [[ -n "$CURRENT" ]]; then
            CURRENT_DIR=$(resolve_path "$CURRENT")
            if [[ -f "$CURRENT_DIR/task.json" ]]; then
                jq '.status = "done"' "$CURRENT_DIR/task.json" > "$CURRENT_DIR/task.json.tmp"
                mv "$CURRENT_DIR/task.json.tmp" "$CURRENT_DIR/task.json"
            fi
        fi

        rm -f "$TRELLIS_DIR/.current-task"
        echo "Finished task"
        ;;

    archive)
        TASK_INPUT="$1"
        if [[ -z "$TASK_INPUT" ]]; then
            echo "Usage: task.sh archive <task-dir>" >&2
            exit 1
        fi

        TASK_DIR=$(resolve_path "$TASK_INPUT")
        ARCHIVE_DIR="$TASKS_DIR/archive"
        mkdir -p "$ARCHIVE_DIR"

        mv "$TASK_DIR" "$ARCHIVE_DIR/"
        echo "Archived: $(repo_relative_path "$TASK_DIR")"
        ;;

    list)
        echo "Active tasks:"
        shopt -s nullglob
        found=0
        for task_dir in "$TASKS_DIR"/*/; do
            if [[ -d "$task_dir" && "$(basename "$task_dir")" != "archive" ]]; then
                task_name=$(basename "$task_dir")
                status="unknown"
                if [[ -f "$task_dir/task.json" ]]; then
                    status=$(jq -r '.status // "unknown"' "$task_dir/task.json" 2>/dev/null || echo "unknown")
                fi
                echo "  - $task_name ($status)"
                found=1
            fi
        done
        if [[ "$found" -eq 0 ]]; then
            echo "  (no active tasks)"
        fi
        ;;

    help|*)
        cat << 'EOF'
Task management for Pi/Trellis workflow

Commands:
  create "Title" [--slug name] [--type frontend|backend|fullstack]
                                Create new task, outputs repo-relative path
  init-context <dir> <type>     Initialize context (frontend|backend|fullstack)
  add-context <dir> <phase> <path> <reason>
                                Add spec to context JSONL
  start <dir>                   Set as current task
  finish                        Complete current task
  archive <dir>                 Move task to archive
  list                          List active tasks

Examples:
  TASK=$(./.trellis/scripts/task.sh create "Add low trust UX" --slug low-trust-ux --type frontend)
  ./.trellis/scripts/task.sh init-context "$TASK" frontend
  ./.trellis/scripts/task.sh add-context "$TASK" implement ".trellis/spec/guides/build-and-verify.md" "Verification commands"
  ./.trellis/scripts/task.sh start "$TASK"
  ./.trellis/scripts/task.sh finish
EOF
        ;;
esac

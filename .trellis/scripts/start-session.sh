#!/bin/bash
# Start a Trellis session for technorino

set -e

REPO_ROOT=$(git rev-parse --show-toplevel 2>/dev/null || pwd)
cd "$REPO_ROOT"

./.trellis/scripts/get-context.sh

echo ""
echo "Read next:"
echo "- README.md"
echo "- docs/code-standards.md"
echo "- docs/system-architecture.md"
echo "- docs/codebase-summary.md"
echo "- .trellis/workflow.md"
echo ""
echo "Common commands:"
echo "- TASK=\$(./.trellis/scripts/task.sh create \"Task title\" --slug task-title --type fullstack)"
echo "- ./.trellis/scripts/task.sh init-context \"\$TASK\" fullstack"
echo "- ./.trellis/scripts/task.sh start \"\$TASK\""

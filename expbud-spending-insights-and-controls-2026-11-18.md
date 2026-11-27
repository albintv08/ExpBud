# ExpBud Spending Insights and Controls

## Build
- Add AI spending insights: let people describe goals and request practical suggestions based on their saved expense history, using Lovable AI Gateway server-side.
- Add configurable per-category alert thresholds and in-app notices when monthly spending reaches a threshold or exceeds its budget.
- Add month-to-month comparisons for income, spending, and category totals.
- Add CSV import with column matching, category matching, validation, and duplicate-safe preview before adding transactions.
- Keep planner data and preferences in the existing browser-persisted workspace; no new database records.

## Technical details
- Use the installed Lovable AI Gateway SDK and its workspace-supported text model through a TanStack server function; never expose credentials in browser code.
- Extend the existing ExpBud screen and storage shape, then verify build, tests, import/alerts/comparison flows, and the AI request path where available.

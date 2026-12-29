# Design Decisions

| Decision | Why | Trade-off |
|---|---|---|
| Keep the LLM code in Python, separate from C++ | Python turns the user's sentence into structured instructions, so we can switch LLMs without changing the C++ | Two programs must exchange messages, which adds work and more places for bugs |
| Use SQLite to store requests | Requests survive a restart, and it's one file with no server to run | Only one write can happen at a time |
| Allow 3 total attempts, then mark the request failed | The error may be temporary, but we don't want to retry forever | A request can fail even if the problem would have cleared up soon after |
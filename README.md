# Area of Rectangles

*this is a problem from the Moldovan ORI 2024 for the 11th class*
*[Official description](https://ance.gov.md/sites/default/files/ol24_info_11_subiectedescriere.rar)*
## Problem

Victor hired children to color rectangles on a large squared sheet of paper. Each child receives a rectangle with width `X` and height `Y`, and colors it centered at the origin.

**Goal:** Compute the **area covered by at least one rectangle** (without overcounting the overlapped ones).

**Input:**

- First line: `N` – number of rectangles.
- Next `N` lines: two integers `X Y` per line.

**Output:**

- One line: the total area.

**Constraints:**

- `1 ≤ N ≤ 10^6` (pretty huge innit)
- `2 ≤ X, Y ≤ 10^7` (all numbers are even)

---

## Solution Idea 
(a combination of sweep line and Pareto frontier)
1. All dimensions are **even**, so we can **divide X and Y by 2** and compute the area for the **top-right quadrant**. Then at the end multiply the result by 4 for the full plane.

2. Construct a vector `u` which, for each X (section), stores the **maximum Y**.
    - This ignores rectangles with the same width but smaller height, since they do **not add extra area**.

3. Build the **Pareto front (`front`)**:
    - **Why ?** , because we do not want to traverse all the values from `u` but only those that really make an impact on the final result.
    - For increasing X, keep only rectangles with **strictly decreasing Y**.
    - Any rectangle with Y smaller or equal to the previous is **completely covered** thus ignore it.

4. Compute the area using:

```math
text{area} = X_1 \cdot Y_1 + \sum_{i=2}^{m} (X_i - X_{i-1}) \cdot Y_i
```

- This sums the vertical “strips” of the Pareto front.

---
Complexity: ```O(N log N)```

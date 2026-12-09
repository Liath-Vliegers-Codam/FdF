# FdF — my notes

## Sources

- [MLX42 README and docs](https://github.com/codam-coding-college/MLX42/blob/master/README.md)
- [Getting started with the MiniLibX (Aurélien Brabant)](https://aurelienbrabant.fr/blog/getting-started-with-the-minilibx)
- [42Barcelona FdF README by ailopez-o](https://github.com/ailopez-o/42Barcelona-FdF/blob/main/README.md)

## MLX42 tips

- Check keys that are **held down** (like `ESC`, or `ctrl` for combinations) in a function registered with `mlx_loop_hook`, using `mlx_is_key_down`. It's less buggy than handling them in a key hook, which only fires on key events.
- Redraw the whole image after every change (zoom, move, rotate): clear it, recalculate all points, draw all lines.

## Error handling pattern

One function that cleans up everything and exits, plus a `malloc` wrapper that uses it. Every allocation is then safe in one line:

```c
void	exit_error(t_data *data, char *msg)
{
	clean_up(data);
	ft_putendl_fd(msg, STDERR_FILENO);
	exit(EXIT_FAILURE);
}

void	*ft_malloc(t_data *data, size_t size)
{
	void	*ptr;

	ptr = malloc(size);
	if (ptr == NULL)
		exit_error(data, "malloc failed");
	return (ptr);
}
```

## Colours (RGBA)

MLX42 stores a colour as one 32-bit number: red, green, blue and alpha (opacity), one byte each.

```
r = 0x81, g = 0x02, b = 0x02, a = 0xFF   →   0x810202FF

colour = r << 24 | g << 16 | b << 8 | a;

r = (colour >> 24) & 0xFF;
g = (colour >> 16) & 0xFF;
b = (colour >> 8) & 0xFF;
a = colour & 0xFF;
```

A map can give a point its colour after a comma, like `10,0xFF0000` (red, without alpha), so the parser adds `FF` for the alpha.

## Drawing lines

A line between two points has to be turned into pixels. Two common ways:

### DDA (what my final code uses)

Take the longest side (`dx` or `dy`) as the number of steps, and move a small float step in x and y each time:

```
steps  = max(|dx|, |dy|)
x_step = dx / steps
y_step = dy / steps
repeat steps times: put_pixel(round(x), round(y)); x += x_step; y += y_step
```

Simple, and it works in every direction, but it uses floats.

### Bresenham (integers only)

Bresenham decides at every x-step whether y should also move, using only integers and a "decision value" `P`. It's written for lines in the **first octant** (going right, with a slope `m` between 0 and 1); every other direction is mirrored or swapped into that case.

```
dx = x2 − x1,  dy = y2 − y1
P  = 2dy − dx
for every x from x1 to x2:
    put_pixel(x, y)
    if P < 0:   P = P + 2dy
    else:       y = y + 1;  P = P + 2dy − 2dx
```

**Worked example:** from `(32, 3)` to `(48, 8)`: `dx = 16`, `dy = 5`, slope `5/16 = 0.3125` → first octant. `2dy = 10`, `2dy − 2dx = −22`, `P0 = 10 − 16 = −6`.

| step | P | x | y |
|---|---|---|---|
| 0 | −6 | 32 | 3 |
| 1 | 4 | 33 | 3 |
| 2 | −18 | 34 | 4 |
| 3 | −8 | 35 | 4 |
| 4 | 2 | 36 | 4 |
| 5 | −20 | 37 | 5 |
| 6 | −10 | 38 | 5 |
| 7 | 0 | 39 | 5 |
| 8 | −22 | 40 | 6 |
| … | … | … | … |
| 16 | −6 | 48 | 8 |

**The 8 octants:** which octant a line is in depends on its direction and slope `m`. To draw it, convert it to octant 1, run Bresenham, and convert each pixel back:

| Octant | Condition | Convert | Draw |
|---|---|---|---|
| 1 | x1 < x2, 0 ≤ m ≤ 1 | nothing | `(x, y)` |
| 2 | y1 < y2, 1 < m < ∞ | swap x and y | `(y, x)` |
| 3 | y1 < y2, −∞ < m < −1 | swap x and y, y = −y | `(y, x)` |
| 4 | x2 < x1, −1 ≤ m ≤ 0 | x = −x | `(x, y)` |
| 5 | x2 < x1, 0 < m ≤ 1 | x = −x, y = −y | `(x, y)` |
| 6 | y2 < y1, 1 < m < ∞ | swap x and y, x = −x, y = −y | `(y, x)` |
| 7 | y2 < y1, −∞ < m < −1 | swap x and y, x = −x | `(y, x)` |
| 8 | x1 < x2, −1 ≤ m < 0 | y = −y | `(x, y)` |

After converting, every example above becomes the same line as the worked example (`dx = 16`, `dy = 5`, `P0 = −6`).

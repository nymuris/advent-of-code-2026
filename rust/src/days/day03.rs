#[allow(unused_imports)]
use crate::util::*;

type Grid = Vec<Vec<u8>>;

fn parse(input: &str) -> Grid {
    input
        .lines()
        .filter(|line| !line.is_empty())
        .map(|line| line.bytes().collect())
        .collect()
}

fn is_tree(grid: &Grid, r: isize, c: isize) -> bool {
    r >= 0
        && c >= 0
        && grid
            .get(r as usize)
            .and_then(|row| row.get(c as usize))
            .is_some_and(|&cell| cell == b'#')
}

fn sum_over_trees(grid: &Grid, count_at: impl Fn(&Grid, isize, isize) -> usize) -> usize {
    let mut total = 0;
    for (r, row) in grid.iter().enumerate() {
        for (c, &cell) in row.iter().enumerate() {
            if cell == b'#' {
                total += count_at(grid, r as isize, c as isize);
            }
        }
    }
    total
}

fn count_squares(grid: &Grid, r: isize, c: isize) -> usize {
    (1..)
        .take_while(|&s| in_bounds(grid, r + s, c + s))
        .filter(|&s| {
            is_tree(grid, r, c + s) && is_tree(grid, r + s, c) && is_tree(grid, r + s, c + s)
        })
        .count()
}

fn in_bounds(grid: &Grid, r: isize, c: isize) -> bool {
    r >= 0 && c >= 0 && (r as usize) < grid.len() && (c as usize) < grid[r as usize].len()
}

fn count_squares_rotated(grid: &Grid, r: isize, c: isize) -> usize {
    let rows = grid.len() as isize;
    let cols = grid[0].len() as isize;
    let max_d = rows.max(cols);

    let mut count = 0;
    for dr in 1..=max_d {
        for dc in 0..=max_d {
            if is_tree(grid, r + dr, c + dc)
                && is_tree(grid, r - dc, c + dr)
                && is_tree(grid, r + dr - dc, c + dc + dr)
            {
                count += 1;
            }
        }
    }
    count
}

pub fn part1(input: &str) -> String {
    sum_over_trees(&parse(input), count_squares).to_string()
}

pub fn part2(input: &str) -> String {
    sum_over_trees(&parse(input), count_squares_rotated).to_string()
}

#[cfg(test)]
mod tests {
    use super::*;

    const EXAMPLE: &str = "";

    #[test]
    #[ignore = "fill in EXAMPLE and expected answer"]
    fn part1_example() {
        assert_eq!(part1(EXAMPLE), "");
    }

    #[test]
    #[ignore = "fill in EXAMPLE and expected answer"]
    fn part2_example() {
        assert_eq!(part2(EXAMPLE), "");
    }
}

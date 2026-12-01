#[allow(unused_imports)]
use crate::util::*;
use std::cmp::Reverse;
use std::collections::HashMap;


pub fn part1(input: &str) -> String {
    let counts = match count_values(input) {
        Ok(c) => c,
        Err(e) => return e,
    };
    if counts.len() < 3 {
        return "Need at least 3 distinct numbers".to_string();
    }

    let mut items: Vec<(i64, u32)> = counts.into_iter().collect();

    items.sort_unstable_by_key(|&(value, count)| (Reverse(count), Reverse(value)));

    let product: i128 = items[..3].iter().map(|&(v, _)| v as i128).product();
    product.to_string()
}

pub fn part2(input: &str) -> String {
    let counts = match count_values(input) {
        Ok(c) => c,
        Err(e) => return e,
    };
    if counts.len() < 3 {
        return "Need at least 3 distinct numbers".to_string();
    }

    let mut items: Vec<(i64, u32)> = counts.into_iter().collect();

    items.sort_unstable_by_key(|&(value, count)| (count, value));

    let product: i128 = items[..3].iter().map(|&(v, _)| v as i128).product();
    product.to_string()
}


fn count_values(input: &str) -> Result<HashMap<i64, u32>, String> {
    let mut counts = HashMap::new();
    for line in input.lines() {
        let line = line.trim();
        if line.is_empty() {
            continue;
        }
        let v: i64 = line.parse().map_err(|_| "Not a number".to_string())?;
        *counts.entry(v).or_insert(0) += 1;
    }
    Ok(counts)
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

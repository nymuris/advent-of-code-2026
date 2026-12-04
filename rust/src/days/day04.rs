#[allow(unused_imports)]
use crate::util::*;

fn fits_period(barcode: &[u8], period: usize) -> bool {
    let mut instructions = vec![b'?'; period];
    for (i, &color) in barcode.iter().enumerate() {
        if color == b'?' {
            continue;
        }
        let slot = &mut instructions[i % period];
        if *slot == b'?' {
            *slot = color;
        } else if *slot != color {
            return false;
        }
    }
    true
}

fn fewest_instructions(barcode: &[u8]) -> usize {
    (1..barcode.len())
        .find(|&period| fits_period(barcode, period))
        .unwrap_or(barcode.len())
}

pub fn part1(input: &str) -> String {
    input
        .lines()
        .filter(|line| !line.is_empty())
        .map(|line| fewest_instructions(line.as_bytes()))
        .sum::<usize>()
        .to_string()
}

pub fn part2(input: &str) -> String {
    let barcode: Vec<u8> = input.lines().flat_map(str::bytes).collect();
    fewest_instructions(&barcode).to_string()
}

#[cfg(test)]
mod tests {
    use super::*;

    const EXAMPLE_PART1: &str = "\
        rgbrgbrgbr\n\
        ?rv\n\
        o??v???y\n\
        ??bg?v??\n\
        ??b?????\n\
        ???\n";

    const EXAMPLE_PART2: &str = "\
        rro??\n\
        ?g\n\
        ?g???\n\
        ??r?????\n\
        ??g?\n\
        ??\n\
        yy?v?o\n\
        ???v\n\
        b?g??\n\
        ?y??v?or\n\
        ????r?o\n\
        ??\n\
        ?????\n\
        ?r??v?r\n";

    #[test]
    fn part1_example() {
        assert_eq!(part1(EXAMPLE_PART1), "16");
    }

    #[test]
    fn part2_example() {
        assert_eq!(part2(EXAMPLE_PART2), "16");
    }
}

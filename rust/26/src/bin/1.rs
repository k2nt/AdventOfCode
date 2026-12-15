use std::collections::HashMap;
use std::io::{self, BufRead};

fn sum_three_most_frequent_ids(nums: &[u32]) -> u32 {
    let mut freq: HashMap<u32, u32> = HashMap::new();
    for &num in nums {
        *freq.entry(num).or_insert(0) += 1;
    }

    let mut first = (0, 0); // (id, count)
    let mut second = (0, 0);
    let mut third = (0, 0);

    for (&id, &count) in &freq {
        if count > first.1 {
            third = second;
            second = first;
            first = (id, count);
        } else if count > second.1 {
            third = second;
            second = (id, count);
        } else if count > third.1 {
            third = (id, count);
        }
    }

    first.0 * second.0 * third.0
}

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let mut nums: Vec<u32> = Vec::new();

    for line in io::stdin().lock().lines() {
        let number: u32 = line?.trim().parse()?;
        nums.push(number);
    }

    // 1A
    let ans_1a = sum_three_most_frequent_ids(&nums);
    println!("1A: {}", ans_1a);

    Ok(())
}

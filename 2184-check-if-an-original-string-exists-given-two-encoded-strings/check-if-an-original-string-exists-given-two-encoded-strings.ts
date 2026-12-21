
function possiblyEquals(s1: string, s2: string): boolean {
    const memo = new Map<string, boolean>();

    function dfs(i: number, j: number, diff: number): boolean {
        const key = `${i},${j},${diff}`;

        if (memo.has(key)) {
            return memo.get(key)!;
        }

        if (i === s1.length && j === s2.length) {
            return diff === 0;
        }

        let result = false;

        // Parse numbers from s1
        if (i < s1.length && /\d/.test(s1[i])) {
            let num = 0;

            for (let k = i; k < s1.length && k < i + 3; k++) {
                if (!/\d/.test(s1[k])) break;

                num = num * 10 + Number(s1[k]);

                if (dfs(k + 1, j, diff + num)) {
                    result = true;
                    break;
                }
            }
        }

        // Parse numbers from s2
        if (!result && j < s2.length && /\d/.test(s2[j])) {
            let num = 0;

            for (let k = j; k < s2.length && k < j + 3; k++) {
                if (!/\d/.test(s2[k])) break;

                num = num * 10 + Number(s2[k]);

                if (dfs(i, k + 1, diff - num)) {
                    result = true;
                    break;
                }
            }
        }

        // Match characters or consume unmatched characters
        if (!result) {
            if (diff > 0 && j < s2.length && /[a-z]/.test(s2[j])) {
                result = dfs(i, j + 1, diff - 1);
            } else if (diff < 0 && i < s1.length && /[a-z]/.test(s1[i])) {
                result = dfs(i + 1, j, diff + 1);
            } else if (
                diff === 0 &&
                i < s1.length &&
                j < s2.length &&
                s1[i] === s2[j] &&
                /[a-z]/.test(s1[i])
            ) {
                result = dfs(i + 1, j + 1, 0);
            }
        }

        memo.set(key, result);
        return result;
    }

    return dfs(0, 0, 0);
}
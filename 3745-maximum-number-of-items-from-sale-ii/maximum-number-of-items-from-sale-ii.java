import java.util.Arrays;

class Solution {
    public int maximumSaleItems(int[][] items, int budget) {
        int n = items.length;
        long cheapestPrice = Long.MAX_VALUE;
        int maxFactor = 0;

        for (int[] item : items) {
            if (item[1] < cheapestPrice) {
                cheapestPrice = item[1];
            }
            if (item[0] > maxFactor) {
                maxFactor = item[0];
            }
        }

        int[] freq = new int[maxFactor + 1];
        for (int[] item : items) {
            freq[item[0]]++;
        }

        // gainByFactor[d] = number of other items j (j != i) such that d divides factor[j]
        int[] gainByFactor = new int[maxFactor + 1];
        for (int d = 1; d <= maxFactor; d++) {
            if (freq[d] == 0) continue;
            int multiples = 0;
            for (int m = d; m <= maxFactor; m += d) {
                multiples += freq[m];
            }
            gainByFactor[d] = Math.max(0, multiples - 1);
        }

        // Sort items by price ascending
        int[][] sorted = new int[n][2];
        for (int i = 0; i < n; i++) {
            sorted[i][0] = items[i][0];
            sorted[i][1] = items[i][1];
        }
        Arrays.sort(sorted, (a, b) -> Integer.compare(a[1], b[1]));

        long remBudget = budget;
        long totalItems = 0;
        long maxBoostedPrice = 2L * cheapestPrice;

        // Only buy value-2 boosted copies if cheaper per item than buying the cheapest item
        for (int i = 0; i < n && remBudget > 0; i++) {
            long price = sorted[i][1];
            if (price > maxBoostedPrice) break;

            int gain = gainByFactor[sorted[i][0]];
            if (gain > 0 && remBudget >= price) {
                long canBuy = Math.min((long) gain, remBudget / price);
                totalItems += canBuy * 2L;
                remBudget -= canBuy * price;
            }
        }

        // Spend remaining budget on value-1 copies of the cheapest item
        if (remBudget > 0) {
            totalItems += remBudget / cheapestPrice;
        }

        return (int) totalItems;
    }
}
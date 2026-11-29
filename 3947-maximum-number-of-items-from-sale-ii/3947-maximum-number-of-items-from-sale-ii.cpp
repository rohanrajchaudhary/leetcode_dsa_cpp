class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int cheapest = items[0][1];
        vector<int> frequency(n + 1, 0);
        vector<int> eligibleCount(n + 1, 0);

        for (int i = 0; i < n; i++) {
            frequency[items[i][0]]++;
            cheapest = min(cheapest, items[i][1]);
        }

        for (int factor = 1; factor <= n; factor++) {
            if (frequency[factor] == 0) {
                continue;
            }

            for (int multiple = factor; multiple <= n; multiple += factor) {
                eligibleCount[factor] += frequency[multiple];
            }

            eligibleCount[factor]--;  // Exclude the purchased item type itself.
        }

        sort(items.begin(), items.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        int answer = 0;

        for (int i = 0; i < n; i++) {
            int factor = items[i][0];
            int price = items[i][1];

            if (price >= 2LL * cheapest || price > budget) {
                break;
            }

            int copies = min(eligibleCount[factor], budget / price);
            answer += 2 * copies;
            budget -= copies * price;
        }

        return answer + budget / cheapest;
    }
};
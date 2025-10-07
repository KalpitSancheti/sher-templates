#include <iostream>
#include <vector>
#include <cmath>
#include <climits>

using namespace std;

class SqrtDecomposition {
private:
    vector<int> arr, block, lazy, lazyValue;
    int n, blockSize;

    void applyLazy(int blockIdx) {
        if (lazy[blockIdx]) {
            for (int i = blockIdx * blockSize; i < min(n, (blockIdx + 1) * blockSize); i++) {
                arr[i] = lazyValue[blockIdx];
            }
            block[blockIdx] = lazyValue[blockIdx] * blockSize;
            lazy[blockIdx] = 0;  // Clear lazy flag
        }
    }

public:
    SqrtDecomposition(vector<int>& input) {
        n = input.size();
        blockSize = ceil(sqrt(n));
        arr = input;
        block.resize(blockSize, 0);
        lazy.resize(blockSize, 0);
        lazyValue.resize(blockSize, 0);

        // Initialize blocks
        for (int i = 0; i < n; i++) {
            block[i / blockSize] += arr[i];
        }
    }

    void rangeUpdate(int l, int r, int x) {
        int startBlock = l / blockSize;
        int endBlock = r / blockSize;

        if (startBlock == endBlock) {
            // Within the same block
            applyLazy(startBlock);
            for (int i = l; i <= r; i++) {
                block[startBlock] -= arr[i];
                arr[i] = x;
                block[startBlock] += arr[i];
            }
        } else {
            // Update partial blocks
            applyLazy(startBlock);
            for (int i = l; i < (startBlock + 1) * blockSize; i++) {
                block[startBlock] -= arr[i];
                arr[i] = x;
                block[startBlock] += arr[i];
            }
            for (int i = startBlock + 1; i < endBlock; i++) {
                lazy[i] = 1;            // Mark block as lazy
                lazyValue[i] = x;       // Set the value to be updated
                block[i] = x * blockSize;  // Update the block sum directly
            }
            applyLazy(endBlock);
            for (int i = endBlock * blockSize; i <= r; i++) {
                block[endBlock] -= arr[i];
                arr[i] = x;
                block[endBlock] += arr[i];
            }
        }
    }

    int rangeQuery(int l, int r) {
        int startBlock = l / blockSize;
        int endBlock = r / blockSize;
        int sum = 0;

        if (startBlock == endBlock) {
            // Within the same block
            applyLazy(startBlock);
            for (int i = l; i <= r; i++) {
                sum += arr[i];
            }
        } else {
            // Query partial blocks
            applyLazy(startBlock);
            for (int i = l; i < (startBlock + 1) * blockSize; i++) {
                sum += arr[i];
            }
            for (int i = startBlock + 1; i < endBlock; i++) {
                if (lazy[i]) {
                    sum += lazyValue[i] * blockSize;
                } else {
                    sum += block[i];
                }
            }
            applyLazy(endBlock);
            for (int i = endBlock * blockSize; i <= r; i++) {
                sum += arr[i];
            }
        }

        return sum;
    }
};

int main() {
    // Example usage
    vector<int> input = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    SqrtDecomposition sqrtDecomp(input);

    cout << "Initial sum (0, 8): " << sqrtDecomp.rangeQuery(0, 8) << endl;

    sqrtDecomp.rangeUpdate(2, 5, 3);
    cout << "Sum after range update (2, 5) to 3: " << sqrtDecomp.rangeQuery(0, 8) << endl;

    sqrtDecomp.rangeUpdate(0, 3, 2);
    cout << "Sum after range update (0, 3) to 2: " << sqrtDecomp.rangeQuery(0, 8) << endl;

    cout << "Query sum (2, 5): " << sqrtDecomp.rangeQuery(2, 5) << endl;

    return 0;
}

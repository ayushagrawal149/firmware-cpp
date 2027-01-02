/*
 * =============================================================================
 *  001_Array / Problem 06 : Longest Healthy Motor-Current Window
 *  Source : Motion Control (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A motor's phase current is sampled into an array. A sample is a SPIKE when
 *  it is strictly greater than iMax. Commutation noise makes isolated spikes
 *  normal, so a contiguous window is considered HEALTHY when it contains at
 *  most K spikes.
 *
 *  To train a thermal model you need the longest healthy window. Return its
 *  start index and length. On ties return the window with the smallest start.
 *  If the array is empty return {start = 0, length = 0}.
 *
 *  EXAMPLE
 *    currents = [3, 9, 4, 10, 2, 2, 11, 3], iMax = 8, K = 1
 *    spikes at indices 1, 3, 6
 *    longest healthy windows: [2..5] and [4..7], both length 4
 *    answer -> start = 2, length = 4
 *
 *  FOLLOW-UP (think, then implement if you have time)
 *    Samples arrive one by one from an ADC interrupt. Can you keep the answer
 *    updated in O(1) amortised per new sample?
 *
 *  CONSTRAINTS
 *    0 <= n <= 10^6, 0 <= K <= n
 *
 *  TARGET : O(n) time, O(1) extra space
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct WindowResult { std::size_t start; std::size_t length; };
//
//  2. class CurrentWindowAnalyzer
//       private:
//         double iMax_;
//         std::size_t maxSpikes_;
//         bool isSpike(double sample) const;
//       public:
//         CurrentWindowAnalyzer(double iMax, std::size_t maxSpikes);
//         WindowResult longestHealthyWindow(const std::vector<double>& currents) const;
//
//  3. Classic variable-size sliding window with two indices `left` and `right`:
//       - move `right` forward, count spikes that enter the window
//       - while spikes > K, move `left` forward and un-count spikes that leave
//       - after the shrink loop, the window [left..right] is healthy
//
//  4. Update the best answer only on a STRICTLY longer window, which gives you
//     the "smallest start on ties" rule for free.
//
//  5. Follow-up: turn left/right/spikeCount/best into member state of a second
//     class StreamingCurrentMonitor with a push(double sample) method.
//
//  6. main(): test the example, K = 0, K >= number of spikes (whole array),
//     an array of only spikes, and an empty array.
// ----------------------------------------------------------------------------

#include <iostream>
#include <vector>
#include <limits>
#include <cmath>
#include <numeric>
#include <stdexcept>

constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();

// Write your code below.
struct WindowResult{
    std::size_t start_idx{}, length{};
};

class CurrentWindowAnalyzer{
private:
    double iMax_;
    std::size_t maxSpikes_;
    bool isSpike(double sample) const {
        return sample > iMax_;
    }

public:
    CurrentWindowAnalyzer(double iMax, std::size_t maxSpikes): iMax_(iMax), maxSpikes_(maxSpikes){
        if (!(iMax_ > 0)){
            throw std::invalid_argument("Arguments should be greater than 0.0");
        }
    }

    WindowResult longestHealthyWindow(const std::vector<double>& currents) const {
        WindowResult best_window;
        std::size_t spikes = 0;
        std::size_t left = 0;
        std::size_t right = 0;

        while (right < currents.size()) {
            // Taking care of the NaN values of current
            if (!std::isfinite(currents[right])) {
                right++;
                left = right;
                spikes = 0;
                continue;        
            }

            // Checking for spikes
            if (currents[right] > iMax_){
                spikes++;
            } 

            // The shrink loop
            while (spikes > maxSpikes_) {
                if (isSpike(currents[left])){
                    spikes--;
                }
                left++;
            }

            // Updating the output result
            if (best_window.length < right - left + 1){
                best_window.start_idx = left;                    
                best_window.length = right - left + 1;
            }

            // Incrementing right pointer
            right++;
        } 
        return best_window;
    }
};

class StreamingCurrentAnalyzer{
private:
    double iMax_;
    std::size_t maxSpikes_;
    bool isSpike(double sample) const {
        return sample > iMax_;
    }
    std::size_t left_;
    std::size_t right_;
    std::vector<std::size_t> spike_idx_;
    std::size_t head_;
    std::size_t count_;
    WindowResult best_;

public:
    StreamingCurrentAnalyzer(double iMax, std::size_t maxSpikes): 
        iMax_(iMax), 
        maxSpikes_(maxSpikes),
        left_{0}, 
        right_{0},
        spike_idx_(maxSpikes_ + 1), 
        head_{0},
        count_{0}{
            if (!(iMax_ > 0)){
                throw std::invalid_argument("Arguments should be greater than 0.0");
        }
    }

    void push(double sample) {
        // Taking care of the NaN values of current
        if (!std::isfinite(sample)) {
            right_++;
            left_ = right_;
            count_ = 0; 
            return;    
        }

        // Checking for spikes
        if (isSpike(sample)){
            spike_idx_[(head_ + count_) % spike_idx_.size()] = right_;
            count_++;
            // The shrink loop
            while (count_ > maxSpikes_) {
                left_ = spike_idx_[head_] + 1;
                head_ = (head_ + 1) % spike_idx_.size();
                count_--;
            }
        } 

        // Updating the output result
        if (best_.length < right_ - left_ + 1){
            best_.start_idx = left_;                    
            best_.length = right_ - left_ + 1;
        }

        // Incrementing right pointer
        right_++;
    }

    WindowResult bestWindow() const {
        return best_;
    }
};

int main(){
    // Testing current Analyzer Window
    std::vector<double> currents = {kNaN, kNaN, kNaN, kNaN, kNaN, kNaN, kNaN, kNaN, kNaN, -2} ;//3, 9, 4, kNaN, 1, 1, 1, 1, kNaN, 10, kNaN, 2, 2, kNaN, 11, 3}; 
    double iMax = 8; 
    std::size_t K = 1;

    CurrentWindowAnalyzer analyzer(iMax, K);
    WindowResult best_window = analyzer.longestHealthyWindow(currents);

    std::cout << "best_window.start_idx = " << best_window.start_idx << std::endl;
    std::cout << "best_window.length = " << best_window.length << std::endl;

    //Streaming Current Analyzer
    StreamingCurrentAnalyzer streamingAnalyzer(iMax, K);
    for (const double current: currents){
        streamingAnalyzer.push(current);
    }

    WindowResult streamingBestWindow = streamingAnalyzer.bestWindow();

    std::cout << "streamingBestWindow.start_idx = " << streamingBestWindow.start_idx << std::endl;
    std::cout << "streamingBestWindow.length = " << streamingBestWindow.length << std::endl;

}
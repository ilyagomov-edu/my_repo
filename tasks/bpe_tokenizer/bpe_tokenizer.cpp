#include "bpe_tokenizer.h"

void BPETokenizer::Train(std::string_view text, int num_merges) {
    merge_rules_.clear();
    std::unordered_map<std::string, int> word_freq;
    std::string current;
    for (char c : text) {
        if (c == ' ') {
            if (!current.empty()) {
                ++word_freq[current];
                current.clear();
            }
        } else {
            current += c;
        }
    }
    if (!current.empty()) {
        ++word_freq[current];
    }
    std::vector<std::pair<std::vector<std::string>, int>> words;
    for (const auto& [word, freq] : word_freq) {
        std::vector<std::string> tokens;
        for (char c : word) {
            tokens.emplace_back(1, c);
        }
        words.emplace_back(std::move(tokens), freq);
    }

    for (int iter = 0; iter < num_merges; ++iter) {
        std::map<std::pair<std::string, std::string>, long long> pair_freq;
        for (const auto& [tokens, freq] : words) {
            for (int i = 0; i + 1 < tokens.size(); ++i) {
                pair_freq[{tokens[i], tokens[i + 1]}] += freq;
            }
        }
        if (pair_freq.empty()) {
            break;
        }
        int best_freq = -1;
        std::pair<std::string, std::string> best_pair;

        for (const auto& [pair, freq] : pair_freq) {
            if (freq > best_freq) {
                best_freq = freq;
                best_pair = pair;
            }
        }
        if (best_freq <= 0) {
            break;
        }
        const auto& left = best_pair.first;
        const auto& right = best_pair.second;
        std::string merged = left + right;
        for (auto& [tokens, _] : words) {
            std::vector<std::string> new_tokens;
            for (int i = 0; i < tokens.size();) {
                if (i + 1 < tokens.size() && tokens[i] == left && tokens[i + 1] == right) {
                    new_tokens.push_back(merged);
                    i += 2;
                } else {
                    new_tokens.push_back(tokens[i]);
                    ++i;
                }
            }
            tokens = std::move(new_tokens);
        }
        merge_rules_.push_back(best_pair);
    }
}

std::vector<std::string> BPETokenizer::Encode(std::string_view word) const {
    std::vector<std::string> tokens;
    for (char c : word) {
        tokens.emplace_back(1, c);
    }
    for (const auto& [left, right] : merge_rules_) {
        std::vector<std::string> new_tokens;
        for (int i = 0; i < tokens.size();) {
            if (i + 1 < tokens.size() && tokens[i] == left && tokens[i + 1] == right) {
                new_tokens.push_back(left + right);
                i += 2;
            } else {
                new_tokens.push_back(tokens[i]);
                ++i;
            }
        }
        tokens = std::move(new_tokens);
    }
    return tokens;
}

const std::vector<std::pair<std::string, std::string>>& BPETokenizer::GetMergeRules() const {
    return merge_rules_;
}

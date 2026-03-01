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

    for (const std::pair<const std::string, int>& obj : word_freq) {
        const std::string& word = obj.first;
        int freq = obj.second;

        std::vector<std::string> tokens;
        for (char c : word) {
            tokens.emplace_back(1, c);
        }
        words.emplace_back(std::move(tokens), freq);
    }

    for (int iter = 0; iter < num_merges; ++iter) {
        std::map<std::pair<std::string, std::string>, int> pair_freq;

        for (const std::pair<std::vector<std::string>, int>& word_fr : words) {
            const std::vector<std::string>& tokens = word_fr.first;
            int freq = word_fr.second;

            for (int i = 0; i + 1 < tokens.size(); ++i) {
                pair_freq[{tokens[i], tokens[i + 1]}] += freq;
            }
        }
        if (pair_freq.empty()) {
            break;
        }
        int best_freq = -1;
        std::pair<std::string, std::string> best_pair;

        for (const std::pair<const std::pair<std::string, std::string>, int>& pair_fr : pair_freq) {
            const std::pair<std::string, std::string>& pair = pair_fr.first;
            int freq = pair_fr.second;
            if (freq > best_freq) {
                best_freq = freq;
                best_pair = pair;
            }
        }
        if (best_freq <= 0) {
            break;
        }
        const std::string& left = best_pair.first;
        const std::string& right = best_pair.second;
        std::string merged = left + right;

        for (std::pair<std::vector<std::string>, int>& word_fr : words) {
            std::vector<std::string>& tokens = word_fr.first;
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

    for (const std::pair<std::string, std::string>& rule : merge_rules_) {
        const std::string& left = rule.first;
        const std::string& right = rule.second;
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

/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <sstream>

// 定义一个 Tokenizer 类，这是面向对象编程 (OOP) 的基础
class SimpleTokenizer {
private:
    // 核心数据结构：哈希表，用于存储 "单词 -> ID" 的映射
    std::map<std::string, int> vocab;

public:
    // 1. 加载词表函数
    bool loadVocab(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open file " << filename << std::endl;
            return false;
        }

        std::string line, word;
        int id;
        
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            if (iss >> word >> id) {
                vocab[word] = id;
            }
        }

        file.close();
        return true;
    }
    
    // 3. 核心功能：BPE 推理逻辑
    // 输入: "unwanted" -> 输出: ["un", "wanted"]
    std::vector<std::string> bpe(const std::string& token) {
        // Step 1: 把单词切分成字符 (u, n, w, a, n, t, e, d)
        std::vector<std::string> word_parts;
        for (char c : token) {
            word_parts.push_back(std::string(1, c));
        }

        // Step 2: 假装我们要合并的规则 (Mock Ranks)
        // 真正的 GSoC 代码里，这个 map 是从文件加载的
        // 这里我们手动写死，假装 "u"和"n" 优先级最高，"wan"和"ted" 其次
        std::map<std::string, int> ranks; 
        ranks["u n"] = 1;       // 优先级 1 (最高)
        ranks["w a"] = 2;
        ranks["a n"] = 3;
        ranks["wa n"] = 4;      // "wa" + "n" -> "wan"
        ranks["t e"] = 5;
        ranks["te d"] = 6;
        ranks["wan ted"] = 7;

        // Step 3: 循环合并 (The Loop)
        while (word_parts.size() > 1) {
            // A. 找到当前所有相邻对里，优先级最高的一对
            std::string best_pair_first;
            std::string best_pair_second;
            int min_rank = 100000; // 设个很大的数
            bool found = false;

            // 遍历 vector，找相邻的一对
            for (size_t i = 0; i < word_parts.size() - 1; ++i) {
                // 刚学的 string 拼接
                std::string pair_key = word_parts[i] + " " + word_parts[i+1];

                // 刚学的 map 查找 (find + iterator)
                auto it = ranks.find(pair_key);
                
                // 如果在规则表里找到了，且优先级更高 (rank 值越小越优先)
                if (it != ranks.end() && it->second < min_rank) {
                    min_rank = it->second;
                    best_pair_first = word_parts[i];
                    best_pair_second = word_parts[i+1];
                    found = true;
                }
            }

            // B. 如果找不到可以合并的了，就结束
            if (!found) break;

            // C. 执行合并！(调用你之前写的 merge_tokens)
            // 假设你之前写的那个函数还在类里面
            word_parts = merge_tokens(word_parts, best_pair_first, best_pair_second);
        }

        return word_parts;
    }
    
    // 2. 编码函数 (String -> IDs)
    std::vector<int> encode(const std::string& text) {
        std::vector<int> tokens;
        std::stringstream ss(text);
        std::string word;
        
        while (ss >> word) {
            auto it = vocab.find(word);
            if (it != vocab.end()) {
                tokens.push_back(it->second);
            } else {
                tokens.push_back(-1);  // 未知词用 -1 表示
            }
        }
        
        return tokens;
    }
    //new
    // 这里的 pair 是指我们要合并的一对字符，比如 first="u", second="n"
    std::vector<std::string> merge_tokens(const std::vector<std::string>& token_splits, 
                                          const std::string& first, 
                                          const std::string& second) {
        std::vector<std::string> new_splits;
        
        // 遍历当前的碎片列表
        for (size_t i = 0; i < token_splits.size(); ++i) {
            // 检查是否发现了我们要找的 "一对" (first, second)
            // 比如当前是 "u"，下一个是 "n"，且我们要找的就是 "u" + "n"
            if (token_splits[i] == first && 
                i < token_splits.size() - 1 && 
                token_splits[i+1] == second) {
                
                // 如果找到了，就把它们拼起来 "un"，放进新列表
                new_splits.push_back(first + second);
                
                // ⚠️ 关键点：因为我们合并了两个变一个，所以要跳过下一个元素
                i++; 
            } else {
                // 如果没找到，就原样放进去
                new_splits.push_back(token_splits[i]);
            }
        }
        return new_splits;
    }
};



int main() {
    SimpleTokenizer tokenizer;
    
    // 我们不需要 loadVocab 也能测这个 BPE 逻辑，因为规则是写死的
    std::string test_word = "unwanted";
    
    std::cout << "Original: " << test_word << std::endl;
    
    // 调用 BPE
    std::vector<std::string> result = tokenizer.bpe(test_word);

    // 打印结果 (刚学的 auto 遍历)
    std::cout << "BPE Result: ";
    for (const auto& s : result) {
        std::cout << "[" << s << "] ";
    }
    std::cout << std::endl;

    return 0;
}
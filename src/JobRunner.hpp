#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <vector>

class JobRunner {
public:
    struct Job {
        std::uint64_t id;
        std::uint64_t runtime;
        std::uint64_t next_id;

    };

    struct Chain {
        std::uint64_t total_runtime;
        std::uint64_t start_id;
        std::uint64_t end_id;
        std::uint64_t job_count;
        std::double_t average_runtime;
    };

    using Jobs = std::vector<Job>;

public:
    JobRunner() = default;

    std::vector<Chain> process(Jobs jobs) { // divide via chain
        // createe adj matrix
        for (auto job : jobs) {
            if (m_adj.count(job.next_id) > 2) {
                throw std::invalid_argument("multiple next ids");
            }
            m_num_of_jobs++;
            m_adj[job.id].push_back(job.next_id);
            m_adj[job.next_id].push_back(job.id);

            m_jobs[job.id] = job;
        }

        // detect chains
        detect_chains();

        // construc  chain
        std::vector<Chain> chains;
        for (auto ids : m_chains) {
            Chain chain{};
            for (auto id : ids) {
                chain.job_count++;
                chain.total_runtime += m_jobs[id].runtime;
                if (m_adj[id].size() == 1) chain.start_id = m_jobs[id].id;
                if (std::find(m_adj[id].begin(), m_adj[id].end(), 0) != m_adj[id].end()) chain.end_id = m_jobs[id].id;
            }
            chain.average_runtime = static_cast<double>(chain.total_runtime) / chain.job_count;
            chains.push_back(chain);
        }

        // sort
        auto comparator = [&](Chain rhs, Chain lhs) -> bool {
            if (rhs.total_runtime == lhs.total_runtime) {
                return rhs.start_id < lhs.start_id;
            }
            else return rhs.total_runtime >= lhs.total_runtime;
        };
        std::sort(chains.begin(), chains.end(), comparator);

        return chains;
    }

    void detect_chains() { // use dfs to detect unique set of chains
        std::map<std::uint64_t, bool> visited;

        auto dfs = [&](auto&& self, std::uint64_t id) -> void {
            if (visited[id] || id == 0) {
                return;
            }
            visited[id] = true;

            m_chains[m_chain_size].push_back(id);

            for (auto next_id: m_adj[id]) {
                if (!visited[next_id]) {
                    self(self, next_id);
                }
            }  
        };

        for (auto& item : m_adj) {
            std::uint64_t id = item.first;
            if (visited[id]) continue;

            m_chains.emplace_back(); // init
            dfs(dfs, id);
            ++m_chain_size;
        }
    }

private:
    std::uint64_t m_num_of_jobs = 0;
    std::uint64_t m_chain_size = 0;

    std::map<std::uint64_t, Job> m_jobs;
    std::map<std::uint64_t, std::vector<std::uint64_t>> m_adj;
    
    std::vector<std::vector<std::uint64_t>> m_chains;
};

    
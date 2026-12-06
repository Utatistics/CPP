#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <queue>
#include <stdexcept>
#include <unordered_set>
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
        clear();

        // createe adj matrix & input verification
        std::vector<std::uint64_t> successors;
        for (auto job : jobs) {
            if (m_jobs.count(job.id)) {
                throw std::invalid_argument("duplicate job ID");
            }
            if (job.id == job.next_id) {
                throw std::invalid_argument("self-reference detected.");
            }
            if (job.runtime == 0) {
                throw std::invalid_argument("runtime needs to be more than 0.");
            }
            if (job.next_id != 0) {
                successors.push_back(job.next_id);
            }
            m_jobs[job.id] = job;

            m_adj[job.id].push_back(job.next_id); 
            m_adj[job.next_id].push_back(job.id); // undirected
        }
        for (auto id : successors) {
            if (m_jobs.count(id) == 0) {
                throw std::invalid_argument("absent successors.");
            }
        }

        // detect chains
        detect_chains();

        // populate chain
        std::vector<Chain> chains;
        for (auto ids : m_chains) {
            Chain chain{};
            for (auto id : ids) { // calculates stats
                chain.job_count++;
                if (m_jobs[id].runtime > std::numeric_limits<std::uint64_t>::max() - chain.total_runtime) {
                       throw std::overflow_error("runtime overflow");
                }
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

private:
    void detect_chains() { // use dfs to detect unique set of chains
        for (auto& item : m_jobs) {
            std::uint64_t id = item.first;
            if (id == 0 || m_visited[id]) continue;

            m_chains.emplace_back(); // init
            bfs(id); //
            ++m_chain_size;
        }
    }

    void bfs(std::uint64_t id) {
        std::queue<std::pair<std::uint64_t, std::uint64_t>> q;

        q.emplace(id, 0);
        m_visited[id] = true;
        m_chains[m_chain_size].push_back(id);

        while (!q.empty()) {
            auto [u, p] = q.front();
            q.pop();
            
            if (m_adj[u].size() > 2) {
                throw std::invalid_argument("multiple predessors.");
            }

            for (auto v : m_adj[u]) {
                if (v == 0 || v == p) continue;
                if (m_visited[v]) {
                    throw std::invalid_argument("cycle detected.");
                }

                m_visited[v] = true;
                m_chains[m_chain_size].push_back(v);
                q.emplace(v, u);
            }
        }
    }

    void clear () {
        m_chain_size = 0;

        m_jobs.clear();    
        m_chains.clear();
        m_adj.clear();
        m_visited.clear();
    }

private:
    std::uint64_t m_chain_size = 0; // used for iterative indexing

    std::map<std::uint64_t, Job> m_jobs;    
    std::vector<std::vector<std::uint64_t>> m_chains;

    std::map<std::uint64_t, std::vector<std::uint64_t>> m_adj;
    std::map<std::uint64_t, bool> m_visited;
    
};

    
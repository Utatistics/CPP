
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

#include "../src/JobRunner.hpp"

void testJobRunner() {
    JobRunner runner;
    using Job = JobRunner::Job;

    // 1. Basic chain reconstruction
    {
        std::vector<Job> jobs = {
            {10, 120, 20},
            {30, 60, 0},
            {20, 180, 30},
            {40, 90, 0}
        };

        auto result = runner.process(jobs);

        assert(result.size() == 2);

        assert(result[0].start_id == 10);
        assert(result[0].end_id == 30);
        assert(result[0].job_count == 3);
        assert(result[0].total_runtime == 360);
        assert(result[0].average_runtime == 120.0);

        assert(result[1].start_id == 40);
        assert(result[1].end_id == 40);
        assert(result[1].job_count == 1);
        assert(result[1].total_runtime == 90);
        assert(result[1].average_runtime == 90.0);
    }

    // 2. Input order should not matter
    {
        std::vector<Job> jobs = {
            {3, 30, 0},
            {1, 10, 2},
            {2, 20, 3}
        };

        auto result = runner.process(jobs);

        assert(result.size() == 1);
        assert(result[0].start_id == 1);
        assert(result[0].end_id == 3);
        assert(result[0].job_count == 3);
        assert(result[0].total_runtime == 60);
    }

    // 3. Multiple independent chains
    {
        std::vector<Job> jobs = {
            {1, 10, 2},
            {2, 20, 0},
            {3, 30, 4},
            {4, 40, 0},
            {5, 50, 0}
        };

        auto result = runner.process(jobs);

        assert(result.size() == 3);

        assert(result[0].start_id == 3);
        assert(result[0].total_runtime == 70);

        assert(result[1].start_id == 5);
        assert(result[1].total_runtime == 50);

        assert(result[2].start_id == 1);
        assert(result[2].total_runtime == 30);
    }

    // 4. Equal total runtime: sort by start ID
    {
        std::vector<Job> jobs = {
            {20, 50, 0},
            {10, 50, 0},
            {30, 50, 0}
        };

        auto result = runner.process(jobs);

        assert(result.size() == 3);
        assert(result[0].start_id == 10);
        assert(result[1].start_id == 20);
        assert(result[2].start_id == 30);
    }

    // 5. Empty input
    {
        std::vector<Job> jobs;

        auto result = runner.process(jobs);

        assert(result.empty());
    }

    // 6. Duplicate job IDs
    {
        std::vector<Job> jobs = {
            {10, 100, 0},
            {10, 200, 0}
        };

        bool thrown = false;

        try {
            runner.process(jobs);
        } 
        catch (const std::invalid_argument&) {
            thrown = true;
        }

        assert(thrown);
    }

    // 7. Missing successor
    {
        std::vector<Job> jobs = {
            {10, 100, 99}
        };

        bool thrown = false;
        try {
            runner.process(jobs);
        } 
        catch (const std::invalid_argument&) {
            thrown = true;
        }

        assert(thrown);
    }

    // 8. Multiple predecessors
    {
        std::vector<Job> jobs = {
            {10, 100, 30},
            {20, 200, 30},
            {30, 300, 0}
        };

        bool thrown = false;

        try {
            runner.process(jobs);
        } 
        catch (const std::invalid_argument&) {
            thrown = true;
        }

        assert(thrown);
    }

    // 9. Cycle detection
    {
        std::vector<Job> jobs = {
            {10, 100, 20},
            {20, 200, 30},
            {30, 300, 10}
        };

        bool thrown = false;

        try {
            runner.process(jobs);
        } 
        catch (const std::invalid_argument&) {
            thrown = true;
        }

        assert(thrown);
    }

    // 10. Self-referencing job
    {
        std::vector<Job> jobs = {
            {10, 100, 10}
        };

        bool thrown = false;

        try {
            runner.process(jobs);
        } 
        catch (const std::invalid_argument&) {
            thrown = true;
        }

        assert(thrown);
    }

    // 11. Zero runtime
    {
        std::vector<Job> jobs = {
            {10, 0, 0}
        };

        bool thrown = false;

        try {
            runner.process(jobs);
        } 
        catch (const std::invalid_argument&) {
            thrown = true;
        }

        assert(thrown);
    }

    // 12. Runtime overflow
    {
        std::vector<Job> jobs = {
            {10, std::numeric_limits<std::uint64_t>::max(), 20},
            {20, 1, 0}
        };

        bool thrown = false;

        try {
            runner.process(jobs);
        } catch (const std::overflow_error&) {
            thrown = true;
        }

        assert(thrown);
    }

    // 13. Large chain
    {
        constexpr std::uint64_t N = 100000;

        std::vector<Job> jobs;
        jobs.reserve(N);

        for (std::uint64_t i = 1; i <= N; ++i) {
            jobs.push_back({
                i,
                1,
                i == N ? 0 : i + 1
            });
        }

        auto result = runner.process(jobs);

        assert(result.size() == 1);
        assert(result[0].start_id == 1);
        assert(result[0].end_id == N);
        assert(result[0].job_count == N);
        assert(result[0].total_runtime == N);
        assert(result[0].average_runtime == 1.0);
    }

    std::cout << "All JobRunner tests passed\n";
}

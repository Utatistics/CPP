#include "test/test.h"

int main () { 
    /*
        make run TEST=OrderBook 
    */

    /* Standard Template Library */
    // testOptional();
    // testVector();
    // testUniquePtr();
    // testSharedPtr()try;
    // testString();
    // testFunction();
    // testAny();
    // testThreadSafeStack();

    /* Mock QRT questions */
    // testCallable();
    // testTaskScheduler();
    // testEventBus();
    // testSignal();
    // testAllocator();
    // testOrderBook();
    testSPSCQueue();
    
    return 0;
}


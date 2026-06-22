#include "profiler.hpp"

void test_function(long long times = 10000000){
    MP_PROFILE_FUNCTION();
    double res = 0;
    for (long long i = 0; i < times; ++i){
        res += i * 0.5;
    }
}

void run_100_times_test_function(){
    MP_PROFILE_FUNCTION();
    for(int i = 0; i <= 100; ++i){
        test_function();
    }
}

int main(){
    run_100_times_test_function();
    mp::ProfilerRegistry<1024>::get().dump_to_json();
    return 0;
}
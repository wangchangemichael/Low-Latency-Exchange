#include "lfqueue.hpp"
#include "thread_utils.hpp"

struct Mystruct
{
    int id_[3];
};


using namespace Common;

void consumption_function(LFQueue<Mystruct> & lf)
{
    using namespace std::literals::chrono_literals;
    std::this_thread::sleep_for(5s);

    while (lf.size())
    {
        const auto * next_read = lf.getNextToRead();
        lf.updateReadIndex();
        std::cout << "Read element from queue at: " << next_read << " with value: " << next_read->id_[0] << ", " << next_read->id_[1] 
        << ", " << next_read->id_[2] << std::endl;

        std::this_thread::sleep_for(1s);
    }

}


int main(int, char**)
{
    using namespace std::literals::chrono_literals;
    LFQueue<Mystruct> lf(std::size_t(50));
    auto consumption_thread = createAndStartThread(-1, "", consumption_function, lf);

    for (int i = 0 ; i < 50; ++i)
    {
        const Mystruct d{i, i*50, i*100};
        *(lf.getNextToWriteTo()) = d;
        lf.updateWriteIndex();

        std::cout << "Produced values: " << d.id_[0] << ", " << d.id_[1] << ", " << d.id_[2] << std::endl;
        std::this_thread::sleep_for(1s);
    }

    consumption_thread->join();

    std::cout << "Main exiting" << std::endl;  
}

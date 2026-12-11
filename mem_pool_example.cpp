#include "mem_pool.hpp"

struct MyStruct
{
    int id_[3];
};


int main(int, char**)
{
    using namespace Common;

    MemPool<double> primitive(50);
    MemPool<MyStruct> mystruct(50);

    for (int i = 0; i < 50; ++i)
    {
        auto * prim = primitive.allocate(i);
        auto * mstruct = mystruct.allocate(MyStruct{i, i+1, i+2});

        std::cout << "allocated primitive value: " << *prim << " at position: " << prim << std::endl;
        std::cout << "allocated mystruct value: " << mstruct->id_[0] <<"," << mstruct->id_[1] << "," << mstruct->id_[2] << " at position: " << mstruct << std::endl;

        if (i % 5 == 0)
        {
            std::cout << "deallocated primitive value: " << *prim << " at position: " << prim << std::endl;
            std::cout << "deallocated mystruct value: " << mstruct->id_[0] << "," << mstruct->id_[1] << "," << mstruct->id_[2] << " at position: " << mstruct << std::endl;

            primitive.deallocate(prim);
            mystruct.deallocate(mstruct);
        }
    }

    return 0;
}
#include <IBuilder.hpp>
#include <IOrderBook.hpp>

class Director{
    private:
    IBuilder* builder;

    public:
    Director(IBuilder&& builder_){
        builder = builder_;
    }

    IOrderBook build(){
        return builder->build();
    }

}
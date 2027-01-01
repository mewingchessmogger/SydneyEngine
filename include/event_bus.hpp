#pragma once 
#include "engine_components.hpp"
struct CollisionEvent{
    uint32_t self{};
    uint32_t other{};
    Collider::Event type{};
};


struct Subscribed{
    int ent{-1};
    int vTableSlot = -1;
};
    struct SubTable {
        constexpr static int PAGE_SIZE = 32;
        std::vector<int*> sparse{};
        std::vector<int> dense{};
        std::vector<std::array<int, 4>> data{}; // NONE, ENTER, EXIT, STAY
        int count{};

        ~SubTable() {
            reset();
        }
        
        void assign(int e, uint32_t funcSlot, Collider::Event evnt){
            int page = e / PAGE_SIZE;
            int offset = e % PAGE_SIZE;

            if (page >= sparse.size()){
                sparse.resize(page + 1, nullptr);
            }

            if (sparse[page] ==  nullptr){
                sparse[page] = new int[PAGE_SIZE];
                std::fill_n(sparse[page], PAGE_SIZE, -1);
            }

            if (sparse[page][offset] != -1) {
                data[sparse[page][offset]][static_cast<uint32_t>(evnt)] = funcSlot; // Update existing data
                return;
            }

            if (count >= dense.size()) {
                dense.resize(count + 1);
                data.resize(count + 1, {-1, -1, -1, -1});
            }

            sparse[page][offset] = count;
            dense[count] = e;
            data[count][static_cast<uint32_t>(evnt)] = funcSlot;
            count++;
        }

        std::array<int, 4>& get(int e){
            int page = e / PAGE_SIZE;
            int offset = e % PAGE_SIZE;

            if (page >= sparse.size() || sparse[page] == nullptr){
                throw std::runtime_error ("page not allocated for this");
            }
            
            int i = sparse[page][offset];
            if (i == -1){
                printf("WARNING!! no valid function slot tied to uint32_t: %u \n", e);
                assert(0);
            }

            return data[i];
        }

        bool hasEntity(int e) {
            int page = e / PAGE_SIZE;
            int offset = e % PAGE_SIZE;

            if (page >= sparse.size()){
                return false;
            }

            return sparse[page][offset] !=  -1;

        }
        void reset(){
            for (int* page : sparse) {
                if(page != nullptr){
                    delete[] page;
                }
            }

            sparse.clear();
            sparse.shrink_to_fit();

            dense.clear();
            dense.shrink_to_fit();
            data.clear();
            data.shrink_to_fit();
            count = 0;
        }

    };


class EventBus{
    private:
    public:
    
    SubTable table{};
    void subscribe(int e, uint32_t funcSlot, Collider::Event evnt){
        table.assign(e, funcSlot, evnt);
    }
    std::array<int, 4>& get(int e){
        return table.get(e);
    }
    bool isEntitySubscribed(int e){
        return table.hasEntity(e);
    }

    std::vector<CollisionEvent> collisions{};
    // std::vector<RaycastEvent> raycastHits{};
    
    // std::vector<Subscribed> permanentSubscribers{};
    // std::vector<Subscribed> transientSubscribers{};
};


#pragma once

class c_cache
{
public:
    static void setup_cache();
    static void update_gamemanager();
    static void update_entities_scatter();
    static void update_camera();

    // Cached data
    inline static std::vector<c_actor*> actor_list;
    inline static c_camera* camera;
    
    // GameManager info
    inline static uint64_t gamemanager_address = 0;
    inline static bool gamemanager_valid = false;

private:
    static uint64_t read_and_decrypt_gamemanager();
    static void clear_invalid_actors();
};

inline c_cache cache;

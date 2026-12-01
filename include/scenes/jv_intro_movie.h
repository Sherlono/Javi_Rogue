#ifndef JV_INTRO_MOVIE_H
#define JV_INTRO_MOVIE_H

#include "jv_constants.h"

#include "bn_regular_bg_items_intro_movie_forest.h"
#include "bn_regular_bg_items_intro_movie_bushes.h"
#include "bn_regular_bg_items_intro_movie_tail_peak_1.h"
#include "bn_regular_bg_items_intro_movie_tail_peak_2.h"
#include "bn_regular_bg_items_intro_movie_shot_2_cat.h"

#include "bn_sprite_items_intro_cat_1.h"
#include "bn_sprite_items_intro_shot_3_sprites.h"
#include "bn_sprite_items_intro_movie_big_bush.h"
#include "bn_sprite_items_cat_climb_sprite.h"
#include "bn_sprite_items_intro_movie_uroboros.h"

namespace jv::Scenes{
struct IntroMovie_1{
    static void Start(){
        IntroMovie_1 instance;
    }
private:
    IntroMovie_1(): _interrupted(false)
        {
            {Shot_1 start_1(_interrupted);}
            if(!_interrupted){Shot_2 start_2(_interrupted);}
            if(!_interrupted){Shot_3 start_3(_interrupted);}
            bn::core::update();
        }
    
    class Shot_1{
    public:
        Shot_1(bool& interrupted):
            _fade_speed(fadespeed::SLOW),
            _fade_color(bn::colors::black),
            cat_sprites{bn::sprite_items::intro_cat_1.create_sprite(-32, 36, 3),
                        bn::sprite_items::intro_cat_1.create_sprite(-34, 13)},
            cat_animations{bn::sprite_animate_action<4>::forever(cat_sprites[0], 16, bn::sprite_items::intro_cat_1.tiles_item(), bn::array<const unsigned short, 4>{3, 4, 3, 5}),
                           bn::sprite_animate_action<4>::forever(cat_sprites[1], 16, bn::sprite_items::intro_cat_1.tiles_item(), bn::array<const unsigned short, 4>{0, 1, 0, 2})},
            bgs{bn::regular_bg_items::intro_movie_forest.create_bg(0, 32),
                bn::regular_bg_items::intro_movie_bushes.create_bg(0, 32)}
            {
                start(interrupted);
            }
    
    private:
        void update(){
            for(bn::sprite_ptr sprite : cat_sprites) sprite.set_x(sprite.x() + bn::fixed(0.15));
            bgs[0].set_x(bgs[0].x() - bn::fixed(0.6));
            bgs[1].set_x(bgs[1].x() - bn::fixed(0.9));
            for(auto& animation : cat_animations) animation.update();
            bn::core::update();
        }

        void start(bool& interrupted){
            for(bn::sprite_ptr sprite : cat_sprites) sprite.set_bg_priority(3);
            bgs[1].set_priority(0);

            bn::music_items::cyberrid.play(0.2);
            for(int i = 0; i < _duration; i++){
                if(bn::keypad::any_pressed()) {
                    interrupted = true;
                    break;
                }

                if(i <= _fade_speed){
                    bn::fixed max;
                    _fade_progress = 1 - bn::fixed(i)/_fade_speed;
                    max = bn::max(_fade_progress, bn::fixed(0));

                    bn::sprite_palettes::set_fade(_fade_color, max);
                    bn::bg_palettes::set_fade(_fade_color, max);
                    update();
                }else if(i < _duration - _fade_speed){
                    update();
                }else{
                    bn::fixed min;
                    _fade_progress = bn::fixed(i - _duration + _fade_speed)/_fade_speed;
                    min = bn::min(_fade_progress, bn::fixed(1));

                    bn::sprite_palettes::set_fade(_fade_color, min);
                    bn::bg_palettes::set_fade(_fade_color, min);
                    
                    update();
                }
            }
        }

        uint8_t _fade_speed;
        const int _duration = 500;
        bn::color _fade_color;
        bn::fixed _volume_decrement, _fade_progress;

        bn::array<bn::sprite_ptr, 2> cat_sprites;
        bn::array<bn::sprite_animate_action<4>, 2> cat_animations;
        bn::array<bn::regular_bg_ptr, 2> bgs;
    };

    class Shot_2{
    public:
        Shot_2(bool& interrupted):
            _fade_speed(fadespeed::SLOW),
            _frame(0),
            _duration(320),
            _cat_bg(bn::regular_bg_items::intro_movie_shot_2_cat.create_bg(0, 20)),
            _bush_sprites_left{ bn::sprite_items::intro_movie_big_bush.create_sprite(-32 - 64 + 64*0, -64 + 64*0, 0),
                                bn::sprite_items::intro_movie_big_bush.create_sprite(-32 - 64 + 64*1, -64 + 64*0, 1),
                                bn::sprite_items::intro_movie_big_bush.create_sprite(-32 - 64 + 64*2, -64 + 64*0, 2),
                                bn::sprite_items::intro_movie_big_bush.create_sprite(-32 - 64 + 64*0, -64 + 64*1, 3),
                                bn::sprite_items::intro_movie_big_bush.create_sprite(-32 - 64 + 64*1, -64 + 64*1, 4),
                                bn::sprite_items::intro_movie_big_bush.create_sprite(-32 - 64 + 64*2, -64 + 64*1, 5),
                                bn::sprite_items::intro_movie_big_bush.create_sprite(-32 - 64 + 64*0, -64 + 64*2, 6),
                                bn::sprite_items::intro_movie_big_bush.create_sprite(-32 - 64 + 64*1, -64 + 64*2, 7),
                                bn::sprite_items::intro_movie_big_bush.create_sprite(-32 - 64 + 64*2, -64 + 64*2, 8),},
            _bush_sprites_right{bn::sprite_items::intro_movie_big_bush.create_sprite( 32 - 64 + 64*0, -64 + 64*0, 2),
                                bn::sprite_items::intro_movie_big_bush.create_sprite( 32 - 64 + 64*1, -64 + 64*0, 1),
                                bn::sprite_items::intro_movie_big_bush.create_sprite( 32 - 64 + 64*2, -64 + 64*0, 0),
                                bn::sprite_items::intro_movie_big_bush.create_sprite( 32 - 64 + 64*0, -64 + 64*1, 5),
                                bn::sprite_items::intro_movie_big_bush.create_sprite( 32 - 64 + 64*1, -64 + 64*1, 4),
                                bn::sprite_items::intro_movie_big_bush.create_sprite( 32 - 64 + 64*2, -64 + 64*1, 3),
                                bn::sprite_items::intro_movie_big_bush.create_sprite( 32 - 64 + 64*0, -64 + 64*2, 8),
                                bn::sprite_items::intro_movie_big_bush.create_sprite( 32 - 64 + 64*1, -64 + 64*2, 7),
                                bn::sprite_items::intro_movie_big_bush.create_sprite( 32 - 64 + 64*2, -64 + 64*2, 6),}
            {
                start(interrupted);
            }
        
    private:
        void update(){
            if(_frame > 80 && _frame < _duration - 130){
                for(bn::sprite_ptr sprite : _bush_sprites_left)  sprite.set_x(sprite.x() - bn::fixed(1.5));
                for(bn::sprite_ptr sprite : _bush_sprites_right) sprite.set_x(sprite.x() + bn::fixed(1.5));
            }
            if(_frame < _duration - 80){
                _cat_bg.set_y(_cat_bg.y() - bn::fixed(0.1));
            }
            bn::core::update();
        }

        void start(bool& interrupted){
            for(bn::sprite_ptr sprite : _bush_sprites_right)  sprite.set_horizontal_flip(true);
            bn::sprite_palettes::set_fade_intensity(0);
            bn::bg_palettes::set_fade_intensity(0);

            for(int i = 0; i < _duration; i++){
                if(bn::keypad::any_pressed()) {
                    interrupted = true;
                    break;
                }

                update();
                _frame++;
            }
        }

        uint8_t _fade_speed;
        int _frame;
        const int  _duration;
        bn::color _fade_color;
        bn::fixed _volume_decrement, _fade_progress;

        bn::regular_bg_ptr _cat_bg;
        bn::array<bn::sprite_ptr, 9> _bush_sprites_left;
        bn::array<bn::sprite_ptr, 9> _bush_sprites_right;
    };

    class Shot_3{
    public:
        Shot_3(bool& interrupted):
            _fade_speed(fadespeed::SLOW),
            _frame(0),
            _duration(500),
            _fade_color(bn::colors::black),
            _cat_head(bn::sprite_items::intro_shot_3_sprites.create_sprite(0, 58 + 32, 0)),
            _bush_sprites{bn::sprite_items::intro_shot_3_sprites.create_sprite(-96, 64 + 16, 1),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite(-32, 64 + 16, 2),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite( 32, 64 + 16, 3),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite( 96, 64 + 16, 4),},
            _bg{bn::regular_bg_items::intro_movie_tail_peak_1.create_bg(0, 45)}
            {
                start(interrupted);
            }
        

    private:
        void update(){
            if(_frame > 80 && _frame < _duration - 260){
                _cat_head.set_y(_cat_head.y() - bn::fixed(0.19));
                for(bn::sprite_ptr sprite : _bush_sprites) sprite.set_y(sprite.y() - bn::fixed(0.1));
                _bg.set_y(_bg.y() - bn::fixed(0.6));
            }
            bn::core::update();
        }

        void start(bool& interrupted){
            for(int i = 0; i < _duration; i++){
                if(bn::keypad::any_pressed()) {
                    interrupted = true;
                    break;
                }

                if(i <= _fade_speed){
                    bn::fixed max;
                    _fade_progress = 1 - bn::fixed(i)/_fade_speed;
                    max = bn::max(_fade_progress, bn::fixed(0));

                    bn::sprite_palettes::set_fade(_fade_color, max);
                    bn::bg_palettes::set_fade(_fade_color, max);

                    update();
                }else if(i < _duration - _fade_speed){
                    update();
                }else{
                    bn::fixed min;
                    _fade_progress = bn::fixed(i - _duration + _fade_speed)/_fade_speed;
                    min = bn::min(_fade_progress, bn::fixed(1));

                    bn::sprite_palettes::set_fade(_fade_color, min);
                    bn::bg_palettes::set_fade(_fade_color, min);

                    update();
                }
                _frame++;
            }
        }

        uint8_t _fade_speed;
        int _frame;
        const int  _duration;
        bn::color _fade_color;
        bn::fixed _volume_decrement, _fade_progress;

        bn::sprite_ptr _cat_head;
        bn::array<bn::sprite_ptr, 4> _bush_sprites;
        bn::regular_bg_ptr _bg;
    };

    class Shot_4{
    public:
        Shot_4(bool& interrupted):
            _fade_speed(fadespeed::SLOW),
            _frame(0),
            _duration(500),
            _fade_color(bn::colors::black),
            _cat_head(bn::sprite_items::intro_shot_3_sprites.create_sprite(0, 58 + 32, 0)),
            _bush_sprites{bn::sprite_items::intro_shot_3_sprites.create_sprite(-96, 64 + 16, 1),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite(-32, 64 + 16, 2),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite( 32, 64 + 16, 3),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite( 96, 64 + 16, 4),},
            _bg{bn::regular_bg_items::intro_movie_tail_peak_1.create_bg(0, 45)}
            {
                start(interrupted);
            }
        
    private:
        void update(){
            if(_frame > 80 && _frame < _duration - 260){
                _cat_head.set_y(_cat_head.y() - bn::fixed(0.19));
                for(bn::sprite_ptr sprite : _bush_sprites) sprite.set_y(sprite.y() - bn::fixed(0.1));
                _bg.set_y(_bg.y() - bn::fixed(0.6));
            }
            bn::core::update();
        }

        void start(bool& interrupted){
            for(int i = 0; i < _duration; i++){
                if(bn::keypad::any_pressed()) {
                    interrupted = true;
                    break;
                }

                if(i <= _fade_speed){
                    bn::fixed max;
                    _fade_progress = 1 - bn::fixed(i)/_fade_speed;
                    max = bn::max(_fade_progress, bn::fixed(0));

                    bn::sprite_palettes::set_fade(_fade_color, max);
                    bn::bg_palettes::set_fade(_fade_color, max);

                    update();
                }else if(i < _duration - _fade_speed){
                    update();
                }else{
                    bn::fixed min;
                    _fade_progress = bn::fixed(i - _duration + _fade_speed)/_fade_speed;
                    min = bn::min(_fade_progress, bn::fixed(1));

                    bn::sprite_palettes::set_fade(_fade_color, min);
                    bn::bg_palettes::set_fade(_fade_color, min);

                    update();
                }
                _frame++;
            }
        }

        uint8_t _fade_speed;
        int _frame;
        const int  _duration;
        bn::color _fade_color;
        bn::fixed _volume_decrement, _fade_progress;

        bn::sprite_ptr _cat_head;
        bn::array<bn::sprite_ptr, 4> _bush_sprites;
        bn::regular_bg_ptr _bg;
    };

    bool _interrupted;
};


struct IntroMovie_2{
    static void Start(){
        IntroMovie_2 instance;
    }
private:
    IntroMovie_2(): _interrupted(false)
        {
            {Shot_1 start_1(_interrupted);}
            if(!_interrupted){Shot_2 start_2(_interrupted);}
            /*if(!_interrupted){Shot_3 start_3(_interrupted);}
            if(!_interrupted){Shot_4 start_4(_interrupted);}*/
            bn::core::update();
        }

    class Shot_1{
    public:
        Shot_1(bool& interrupted):
            _fade_speed(fadespeed::SLOW),
            _fade_color(bn::colors::black),
            cat_sprite(bn::sprite_items::cat_climb_sprite.create_sprite(-32 + x_offset, -48, 0)),
            bg(bn::regular_bg_items::intro_movie_tail_peak_2.create_bg(64 + x_offset, 0))
            {
                start(interrupted);
            }
    
    private:
        void update(int frame){
            if(frame == 80){
                cat_sprite.set_position(cat_sprite.x() + 12, cat_sprite.y() + 12);
            }else if(frame == 160){
                cat_sprite.set_position(cat_sprite.x() + 18, cat_sprite.y() - 2);
                cat_sprite = bn::sprite_items::cat_climb_sprite.create_sprite(cat_sprite.position(), 1);
                cat_sprite.set_bg_priority(0);
            }else if(frame == 240){
                cat_sprite.set_position(cat_sprite.x() + 40, cat_sprite.y() + 14);
                cat_sprite = bn::sprite_items::cat_climb_sprite.create_sprite(cat_sprite.position(), 2);
                cat_sprite.set_bg_priority(0);
            }else if(frame == 320){
                cat_sprite.set_position(cat_sprite.x() + 57, cat_sprite.y() + 50);
                cat_sprite = bn::sprite_items::cat_climb_sprite.create_sprite(cat_sprite.position(), 3);
                cat_sprite.set_bg_priority(0);
                _fade_speed = fadespeed::MEDIUM;
            }

            cat_sprite.set_x(cat_sprite.x() - bn::fixed(0.3));
            bg.set_x(bg.x() - bn::fixed(0.3));
            
            bn::core::update();
        }

        void start(bool& interrupted){
            cat_sprite.set_bg_priority(0);
            bg.set_priority(0);

            bn::music_items::cyberrid.play(0.2);
            for(int frame = 0; frame < _duration; frame++){
                if(bn::keypad::any_pressed()) {
                    interrupted = true;
                    break;
                }

                if(frame <= _fade_speed){
                    bn::fixed max;
                    _fade_progress = 1 - bn::fixed(frame)/_fade_speed;
                    max = bn::max(_fade_progress, bn::fixed(0));

                    bn::sprite_palettes::set_fade(_fade_color, max);
                    bn::bg_palettes::set_fade(_fade_color, max);
                    update(frame);
                }else if(frame < _duration - _fade_speed){
                    update(frame);
                }else{
                    bn::fixed min;
                    _fade_progress = bn::fixed(frame - _duration + _fade_speed)/_fade_speed;
                    min = bn::min(_fade_progress, bn::fixed(1));

                    bn::sprite_palettes::set_fade(_fade_color, min);
                    bn::bg_palettes::set_fade(_fade_color, min);
                    
                    update(frame);
                }
            }
        }

        uint8_t _fade_speed;
        const int _duration = 500, x_offset = 32;
        bn::color _fade_color;
        bn::fixed _volume_decrement, _fade_progress;

        bn::sprite_ptr cat_sprite;
        bn::regular_bg_ptr bg;
    };

    class Shot_2{
    public:
        Shot_2(bool& interrupted):
            _fade_speed(fadespeed::SLOW),
            _left_eye{bn::sprite_items::intro_movie_uroboros.create_sprite(-96, 0 + _y_offset, 0),  
                      bn::sprite_items::intro_movie_uroboros.create_sprite(-64, 0 + _y_offset, 1),  
                      bn::sprite_items::intro_movie_uroboros.create_sprite(-96, 32 + _y_offset, 2), 
                      bn::sprite_items::intro_movie_uroboros.create_sprite(-64, 32 + _y_offset, 3), 
                      bn::sprite_items::intro_movie_uroboros.create_sprite(-32, 32 + _y_offset, 4)} ,
            _right_eye{bn::sprite_items::intro_movie_uroboros.create_sprite(96, 36 + _y_offset, 5),  
                      bn::sprite_items::intro_movie_uroboros.create_sprite(64, 36 + _y_offset, 6),  
                      bn::sprite_items::intro_movie_uroboros.create_sprite(32, 36 + _y_offset, 7)}, 
            _nostrils{bn::sprite_items::intro_movie_uroboros.create_sprite(-14, 70 + _y_offset, 8),  
                      bn::sprite_items::intro_movie_uroboros.create_sprite(14,  70 + _y_offset, 8)} 
            {
                start(interrupted);
            }
        
    private:
        void move_face_y(bn::fixed y){
            for(bn::sprite_ptr sprite : _left_eye) sprite.set_y(sprite.y() + y);
            for(bn::sprite_ptr sprite : _right_eye) sprite.set_y(sprite.y() + y);
            for(bn::sprite_ptr sprite : _nostrils) sprite.set_y(sprite.y() + y);
        }

        void update(){
            if(_frame >= 30 && _frame <= 160) move_face_y(-bn::fixed(0.6));
            bn::core::update();
        }

        void start(bool& interrupted){
            bn::sprite_palettes::set_fade_intensity(0);
            bn::bg_palettes::set_fade_intensity(0);

            _nostrils[1].set_horizontal_flip(true);

            for(int i = 0; i < _duration; i++){
                if(bn::keypad::any_pressed()) {
                    interrupted = true;
                    break;
                }

                update();
                _frame++;
            }
        }

        uint8_t _fade_speed;
        int _frame = 0;
        const int _duration = 320, _y_offset = 96;
        bn::color _fade_color;
        bn::fixed _volume_decrement, _fade_progress;

        bn::array<bn::sprite_ptr, 5> _left_eye;
        bn::array<bn::sprite_ptr, 3> _right_eye;
        bn::array<bn::sprite_ptr, 2> _nostrils;
    };

    /*class Shot_3{
    public:
        Shot_3(bool& interrupted):
            _fade_speed(fadespeed::SLOW),
            _frame(0),
            _duration(500),
            _fade_color(bn::colors::black),
            _cat_head(bn::sprite_items::intro_shot_3_sprites.create_sprite(0, 58 + 32, 0)),
            _bush_sprites{bn::sprite_items::intro_shot_3_sprites.create_sprite(-96, 64 + 16, 1),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite(-32, 64 + 16, 2),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite( 32, 64 + 16, 3),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite( 96, 64 + 16, 4),},
            _bg{bn::regular_bg_items::intro_movie_tail_peak_1.create_bg(0, 45)}
            {
                start(interrupted);
            }
        

    private:
        void update(){
            if(_frame > 80 && _frame < _duration - 260){
                _cat_head.set_y(_cat_head.y() - bn::fixed(0.19));
                for(bn::sprite_ptr sprite : _bush_sprites) sprite.set_y(sprite.y() - bn::fixed(0.1));
                _bg.set_y(_bg.y() - bn::fixed(0.6));
            }
            bn::core::update();
        }

        void start(bool& interrupted){
            for(int i = 0; i < _duration; i++){
                if(bn::keypad::any_pressed()) {
                    interrupted = true;
                    break;
                }

                if(i <= _fade_speed){
                    bn::fixed max;
                    _fade_progress = 1 - bn::fixed(i)/_fade_speed;
                    max = bn::max(_fade_progress, bn::fixed(0));

                    bn::sprite_palettes::set_fade(_fade_color, max);
                    bn::bg_palettes::set_fade(_fade_color, max);

                    update();
                }else if(i < _duration - _fade_speed){
                    update();
                }else{
                    bn::fixed min;
                    _fade_progress = bn::fixed(i - _duration + _fade_speed)/_fade_speed;
                    min = bn::min(_fade_progress, bn::fixed(1));

                    bn::sprite_palettes::set_fade(_fade_color, min);
                    bn::bg_palettes::set_fade(_fade_color, min);

                    update();
                }
                _frame++;
            }
        }

        uint8_t _fade_speed;
        int _frame;
        const int  _duration;
        bn::color _fade_color;
        bn::fixed _volume_decrement, _fade_progress;

        bn::sprite_ptr _cat_head;
        bn::array<bn::sprite_ptr, 4> _bush_sprites;
        bn::regular_bg_ptr _bg;
    };

    class Shot_4{
    public:
        Shot_4(bool& interrupted):
            _fade_speed(fadespeed::SLOW),
            _frame(0),
            _duration(500),
            _fade_color(bn::colors::black),
            _cat_head(bn::sprite_items::intro_shot_3_sprites.create_sprite(0, 58 + 32, 0)),
            _bush_sprites{bn::sprite_items::intro_shot_3_sprites.create_sprite(-96, 64 + 16, 1),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite(-32, 64 + 16, 2),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite( 32, 64 + 16, 3),
                          bn::sprite_items::intro_shot_3_sprites.create_sprite( 96, 64 + 16, 4),},
            _bg{bn::regular_bg_items::intro_movie_tail_peak_1.create_bg(0, 45)}
            {
                start(interrupted);
            }
        
    private:
        void update(){
            if(_frame > 80 && _frame < _duration - 260){
                _cat_head.set_y(_cat_head.y() - bn::fixed(0.19));
                for(bn::sprite_ptr sprite : _bush_sprites) sprite.set_y(sprite.y() - bn::fixed(0.1));
                _bg.set_y(_bg.y() - bn::fixed(0.6));
            }
            bn::core::update();
        }

        void start(bool& interrupted){
            for(int i = 0; i < _duration; i++){
                if(bn::keypad::any_pressed()) {
                    interrupted = true;
                    break;
                }

                if(i <= _fade_speed){
                    bn::fixed max;
                    _fade_progress = 1 - bn::fixed(i)/_fade_speed;
                    max = bn::max(_fade_progress, bn::fixed(0));

                    bn::sprite_palettes::set_fade(_fade_color, max);
                    bn::bg_palettes::set_fade(_fade_color, max);

                    update();
                }else if(i < _duration - _fade_speed){
                    update();
                }else{
                    bn::fixed min;
                    _fade_progress = bn::fixed(i - _duration + _fade_speed)/_fade_speed;
                    min = bn::min(_fade_progress, bn::fixed(1));

                    bn::sprite_palettes::set_fade(_fade_color, min);
                    bn::bg_palettes::set_fade(_fade_color, min);

                    update();
                }
                _frame++;
            }
        }

        uint8_t _fade_speed;
        int _frame;
        const int  _duration;
        bn::color _fade_color;
        bn::fixed _volume_decrement, _fade_progress;

        bn::sprite_ptr _cat_head;
        bn::array<bn::sprite_ptr, 4> _bush_sprites;
        bn::regular_bg_ptr _bg;
    };
    */
   
    bool _interrupted;
};

}

#endif
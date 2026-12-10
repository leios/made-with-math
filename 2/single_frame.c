/*------------single_frame.c--------------------------------------------------//
 Purpose: This file generates a single frame with a quibble scribble
//----------------------------------------------------------------------------*/

#include <stdio.h>
#include "quibble.h"

// This finds the platform and device you are working on.
// You can find the precise one with qbinfo
void find_platform_device(int *platform, int *device, int argc, char **argv){
    if (argc == 1){
        fprintf(stderr, "No platform or device provided, defaulting to 0 0!\n");
    }
    else if (argc == 2){
        fprintf(stderr, "Too few arguments provided. Defaulting to 0 0!\n");
    }
    else if (argc > 3){
        fprintf(stderr, "Too many arguments provided. Defaulting to 0 0!\n");
    }
    else {
        *platform = strtol(argv[1], NULL, 10);
        *device = strtol(argv[2], NULL, 10);
        printf("Platform %d\nDevice %d\n", *platform, *device);
    }
}


int main(int argc, char **argv){

    int platform = 0;
    int device = 0;
        
    quibble_program qp = qb_parse_program_file("main.qbl");
    find_platform_device(&platform, &device, argc, argv);

    qb_configure_program(&qp, platform, device);

    qb_output_program_to_file(qp, "program.txt");

    int width = 1920;
    int height = 1080;
    quibble_pixels qpix = 
        qb_create_pixel_array(qp, width, height, PRGBA8888);

    float world_size_x = 4;
    float ppu = width / world_size_x;
    float world_size_y = height/ppu;

    float world_position_x = 0;
    float world_position_y = 0;

    quibble_simple_camera qcam = qb_create_simple_camera(ppu,
                                                         world_size_x,
                                                         world_size_y,
                                                         world_position_x,
                                                         world_position_y);

    qb_set_args(&qp, "bg_color", 2,
                "quibble_pixels_prgba8888 qpix", qpix,
                "quibble_simple_camera qcam", &qcam);

    qb_set_args(&qp, "main_scribble", 2,
                "quibble_pixels_prgba8888 qpix", qpix,
                "quibble_simple_camera qcam", &qcam);

    qb_run(qp, "bg_color", width*height, 256);
    qb_run(qp, "main_scribble", 1024, 256);

    qb_pixels_device_to_host(qpix);
    qb_write_png_file("check.png", qpix);

    qb_free_program(qp);
    qb_free_pixels(qpix);

    return 0;
}

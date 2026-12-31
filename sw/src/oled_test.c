/*
 * oled_test.c
 *
 *  Created on: Nov 9, 2026
 *      Author: naomi.wolff
 */
#include "xgpio.h"
#include "sleep.h"
#include "xparameters.h"

int main(void){

	XGpio btn_dev;
	XGpio_Initialize(&btn_dev, XPAR_AXI_GPIO_0_DEVICE_ID);
	XGpio_SetDataDirection(&btn_dev, 1, 0xFFFFFFFF);

	int message_state = 0;
	int last_btn_state = 0;

	int h_offset = 0;
	int v_offset = 0;

	int force_redraw = 1;

	while(1){
		int btn_val = XGpio_DiscreteRead(&btn_dev, 1);

		if((btn_val != 0 && last_btn_state == 0) || force_redraw){

			if(btn_val == 1){
				message_state = (message_state + 1) % 4;
				h_offset = 0;
				v_offset = 0;
			} else if(btn_val == 8){
				h_offset++;
			} else if(btn_val == 4){
				if(h_offset > 0) h_offset--;
			} else if(btn_val == 2){
				v_offset++;
			} else if(btn_val == 16){
				v_offset--;
			}

			force_redraw = 0;
			clear();

			char* lines[10];
			int total_lines = 0;

			switch(message_state){
			case 0:
				lines[0] = ":) startup";
				lines[1] = "L/R to pan";
				lines[2] = "U/D to scroll";
				lines[3] = "Center for next";
				lines[4] = "";
				lines[5] = "";
				lines[6] = "Naomi Wolff - ECE311";
				lines[7] = "";
				total_lines = 8;
				break;
			case 1:
				lines[0] = "";
				lines[1] = "A long time ago in a galaxy far,";
				lines[2] = "far away...";
				total_lines = 3;
				break;
			case 2:
				lines[0] = "";
				lines[1] = "      STAR";
				lines[2] = "      WARS";
				total_lines = 3;
				break;
			case 3:
				lines[0] = "Episode II";
				lines[1] = "ATTACK OF THE CLONES";
				lines[2] = "There is unrest in the Galactic";
				lines[3] = "Senate. Several thousand solar";
				lines[4] = "systems have declared their";
				lines[5] = "intentions to leave the Republic.";
				lines[6] = "";
				total_lines = 7;
				break;
			}

			if(v_offset < 0) v_offset = total_lines - 1;
			v_offset = v_offset % total_lines;

			for(int row = 0; row < 4; row++){
				int current_line = (row + v_offset) % total_lines;

					char* text_ptr = lines[current_line];
					for(int i = 0; i < h_offset; i++){
						if(*text_ptr != '\0'){
							text_ptr++;
						}
					}
					print_message(text_ptr, row);
			}
			usleep(200000);
		}
		last_btn_state = btn_val;
	}
	return(1);
}


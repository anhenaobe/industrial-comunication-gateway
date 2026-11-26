#ifndef POC_NETWORK_H
#define POC_NETWORK_H

#include "frame.h"

/* Called only by main; no waits for link, DHCP lease or packet delivery. */
int poc_network_init(void);
void poc_network_tick(void);
void poc_network_forward(const struct poc_frame *frame,
			 enum poc_sequence_state sequence_state);

#endif

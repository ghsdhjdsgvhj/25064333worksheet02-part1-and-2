SRC_DIR := source
DRV_DIR := drivers
ISO_DIR := iso
GRUB_DIR := $(ISO_DIR)/boot/grub
STAGE2 := $(GRUB_DIR)/stage2_eltorito
ISO := os.iso
WSL_PROJECT := /mnt/c/Users/ACER/Downloads/worksheet2

.PHONY: all task1 task2 task3 task4 build-task1 build-task2 build-task3 \
	iso-task1 iso-task2 iso-task3 run-task1 run-task1-trace run-task2 \
	run-task3 part2 run-part2 run-part2-task1 run-part2-task2 run-part2-task3 \
	run-part2-curses iso-part2 iso run run-nographic \
	run-curses run-trace clean

all: build-task3

build-task1:
	wsl.exe -d Ubuntu -- bash -lc "cd $(WSL_PROJECT) && bash source/build.sh 1"

build-task2:
	wsl.exe -d Ubuntu -- bash -lc "cd $(WSL_PROJECT) && bash source/build.sh 2"

build-task3:
	wsl.exe -d Ubuntu -- bash -lc "cd $(WSL_PROJECT) && bash source/build.sh 3"

build-part2-task1:
	wsl.exe -d Ubuntu -- bash -lc "cd $(WSL_PROJECT) && bash source/build.sh 31"

build-part2-task2:
	wsl.exe -d Ubuntu -- bash -lc "cd $(WSL_PROJECT) && bash source/build.sh 32"

build-part2-task3:
	wsl.exe -d Ubuntu -- bash -lc "cd $(WSL_PROJECT) && bash source/build.sh 33"

iso-task1: build-task1
	@test -f "$(STAGE2)" || (echo "Missing $(STAGE2). Copy stage2_eltorito into iso/boot/grub/." && exit 1)
	cp kernel.elf $(ISO_DIR)/boot/kernel.elf
	wsl.exe -d Ubuntu -- bash -lc "set -e; cd $(WSL_PROJECT); genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso"

iso-task2: build-task2
	@test -f "$(STAGE2)" || (echo "Missing $(STAGE2). Copy stage2_eltorito into iso/boot/grub/." && exit 1)
	cp kernel.elf $(ISO_DIR)/boot/kernel.elf
	wsl.exe -d Ubuntu -- bash -lc "set -e; cd $(WSL_PROJECT); genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso"

iso-task3: build-task3
	@test -f "$(STAGE2)" || (echo "Missing $(STAGE2). Copy stage2_eltorito into iso/boot/grub/." && exit 1)
	cp kernel.elf $(ISO_DIR)/boot/kernel.elf
	wsl.exe -d Ubuntu -- bash -lc "set -e; cd $(WSL_PROJECT); genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso"

iso-part2-task1: build-part2-task1
	@test -f "$(STAGE2)" || (echo "Missing $(STAGE2). Copy stage2_eltorito into iso/boot/grub/." && exit 1)
	cp kernel.elf $(ISO_DIR)/boot/kernel.elf
	wsl.exe -d Ubuntu -- bash -lc "set -e; cd $(WSL_PROJECT); genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso"

iso-part2-task2: build-part2-task2
	@test -f "$(STAGE2)" || (echo "Missing $(STAGE2). Copy stage2_eltorito into iso/boot/grub/." && exit 1)
	cp kernel.elf $(ISO_DIR)/boot/kernel.elf
	wsl.exe -d Ubuntu -- bash -lc "set -e; cd $(WSL_PROJECT); genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso"

iso-part2-task3: build-part2-task3
	@test -f "$(STAGE2)" || (echo "Missing $(STAGE2). Copy stage2_eltorito into iso/boot/grub/." && exit 1)
	cp kernel.elf $(ISO_DIR)/boot/kernel.elf
	wsl.exe -d Ubuntu -- bash -lc "set -e; cd $(WSL_PROJECT); genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso"

task1: run-task1
task2: run-task2
task3: run-task3
part2: run-part2

iso-part2: iso-task3

run-part2: iso-task3
	qemu-system-i386 -boot d -cdrom $(ISO) -m 32

run-part2-curses: iso-task3
	qemu-system-i386 -display curses -monitor telnet::45454,server,nowait -serial mon:stdio \
		-d cpu -D logQ.txt -boot d -cdrom $(ISO) -m 32

task4:
	@echo "Task 4 is documentation-only: update README.md and add the required screenshots."

run-task1: iso-task1
	qemu-system-i386 -boot d -cdrom $(ISO) -m 32

run-task1-trace: iso-task1
	qemu-system-i386 -nographic -boot d -cdrom $(ISO) -m 32 -d cpu -D logQ.txt

run-task2: iso-task2
	qemu-system-i386 -boot d -cdrom $(ISO) -m 32

run-task3: iso-task3
	qemu-system-i386 -boot d -cdrom $(ISO) -m 32

run-part2-task1: iso-part2-task1
	qemu-system-i386 -display gtk -k en-us -boot d -cdrom $(ISO) -m 32

run-part2-task2: iso-part2-task2
	qemu-system-i386 -display gtk -k en-us -boot d -cdrom $(ISO) -m 32

run-part2-task3: iso-part2-task3
	qemu-system-i386 -display gtk -k en-us -boot d -cdrom $(ISO) -m 32

iso: iso-task3

run: run-task3

run-nographic: iso-task3
	qemu-system-i386 -nographic -boot d -cdrom $(ISO) -m 32

run-curses: iso-task3
	qemu-system-i386 -display curses -monitor telnet::45454,server,nowait -serial mon:stdio \
		-d cpu -D logQ.txt -boot d -cdrom $(ISO) -m 32

run-trace: iso-task3
	qemu-system-i386 -nographic -boot d -cdrom $(ISO) -m 32 -d cpu -D logQ.txt

clean:
	rm -f source/*.o tasks/task1/*.o tasks/task2/*.o tasks/task3/*.o \
		kernel.elf $(ISO) logQ.txt \
		$(ISO_DIR)/boot/kernel.elf
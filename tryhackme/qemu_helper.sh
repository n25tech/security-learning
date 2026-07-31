#!/bin/bash

run_vm() {
	echo "$1"
        local display_opt="-nographic"
        if [[ $1 == "graphic" ]]; then
          display_opt="-display gtk"
        fi

        qemu-system-x86_64 \
          -enable-kvm \
          -cpu host \
          -smp 4 \
          -m 4G \
          -drive file=kali-linux-2026.2-qemu-amd64.qcow2,format=qcow2 \
          -netdev user,id=net0,hostfwd=tcp::2222-:22 \
          -device virtio-net-pci,netdev=net0 \
	  $display_opt
}

print_help() {
        echo "specify one of run_graphic_vm or run_srv_vm"
}

case $1 in
        run_grap*)
                run_vm "graphic"
                ;;
	run_srv*)
		run_vm
		;;
        *)
                print_help
                ;;
esac


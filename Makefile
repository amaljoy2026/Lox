.PHONY: clean All

All:
	@echo "==========Building project:[ Lox - Debug ]=========="
	@cd "Lox" && "$(MAKE)" -f  "Lox.mk"
clean:
	@echo "==========Cleaning project:[ Lox - Debug ]----------"
	@cd "Lox" && "$(MAKE)" -f  "Lox.mk" clean

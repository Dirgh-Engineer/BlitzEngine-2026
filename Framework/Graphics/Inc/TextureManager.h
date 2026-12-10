#pragma once

#include "Texture.h"

namespace BlitzEngine::Graphics
{
	using TextureId = std::size_t;

	// Loads each file once and hands out ids. Every LoadTexture needs a matching ReleaseTexture.
	class TextureManager final
	{
	public:
		static void StaticInitialize(const std::filesystem::path& rootDirectory);
		static void StaticTerminate();
		static TextureManager* Get();

		TextureManager() = default;
		~TextureManager();

		TextureManager(const TextureManager&) = delete;
		TextureManager(TextureManager&&) = delete;
		TextureManager& operator=(const TextureManager&) = delete;
		TextureManager& operator=(TextureManager&&) = delete;

		void SetRootDirectory(const std::filesystem::path& root);

		// fileName is relative to the root directory unless useRootDir is false
		TextureId LoadTexture(const std::filesystem::path& fileName, bool useRootDir = true);
		const Texture* GetTexture(TextureId id);
		void ReleaseTexture(TextureId id);

		void BindVS(TextureId id, uint32_t slot) const;
		void BindPS(TextureId id, uint32_t slot) const;

	private:
		struct Entry
		{
			std::unique_ptr<Texture> texture;
			uint32_t refCount = 0;
		};

		std::unordered_map<TextureId, Entry> mTextures;
		std::filesystem::path mRootDirectory;
	};
}
